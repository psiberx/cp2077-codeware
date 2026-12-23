#include "CallbackSystem.hpp"
#include "App/Callback/Controllers/ComponentScriptToggleHook.hpp"
#include "App/Callback/Controllers/EntityAssembleHook.hpp"
#include "App/Callback/Controllers/EntityAttachHook.hpp"
#include "App/Callback/Controllers/EntityDetachHook.hpp"
#include "App/Callback/Controllers/EntityExtractHook.hpp"
#include "App/Callback/Controllers/EntityInitializeHook.hpp"
#include "App/Callback/Controllers/EntityReassembleHook.hpp"
#include "App/Callback/Controllers/EntityUninitializeHook.hpp"
#include "App/Callback/Controllers/GameSessionController.hpp"
#include "App/Callback/Controllers/InkSpawningController.hpp"
#include "App/Callback/Controllers/PlayerSpawnedHook.hpp"
#include "App/Callback/Controllers/RawInputHook.hpp"
#include "App/Callback/Controllers/ResourceLoadHook.hpp"
#include "App/Callback/Controllers/ResourcePostLoadHook.hpp"
#include "App/Callback/Controllers/VehicleLightControlHook.hpp"
#include "App/Callback/Events/GameSessionEvent.hpp"
#include "App/Scripting/ScriptableService.hpp"
#include "Red/Shared/InkSystem.hpp"

App::CallbackSystem::CallbackSystem()
    : m_restored(false)
    , m_pregame(false)
{
    RegisterController<GameSessionController>();
    RegisterController<InkSpawningController>();
    RegisterController<EntityExtractHook>();
    RegisterController<EntityAssembleHook>();
    RegisterController<EntityInitializeHook>();
    RegisterController<EntityReassembleHook>();
    RegisterController<EntityAttachHook>();
    RegisterController<EntityDetachHook>();
    RegisterController<EntityUninitializeHook>();
    RegisterController<ComponentScriptToggleHook>();
    RegisterController<VehicleLightControlHook>();
    RegisterController<PlayerSpawnedHook>();
    RegisterController<ResourceLoadHook>();
    RegisterController<ResourcePostLoadHook>();
    RegisterController<RawInputHook>();
}

void App::CallbackSystem::OnWorldAttached(Red::world::RuntimeScene*)
{
    {
        auto& handler = Red::InkSystem::Get()->GetSystemRequestsHandler();
        Red::CallVirtual(handler.instance, "IsPreGame", m_pregame);
    }

    DispatchNativeEvent<GameSessionEvent>(SessionBeforeStartEventName, m_pregame, m_restored);
}

void App::CallbackSystem::OnBeforeWorldDetach(Red::world::RuntimeScene* aScene)
{
    DispatchNativeEvent<GameSessionEvent>(SessionBeforeEndEventName, m_pregame, m_restored);
}

void App::CallbackSystem::OnWorldDetached(Red::world::RuntimeScene* aScene)
{
    DispatchNativeEvent<GameSessionEvent>(SessionEndEventName, m_pregame, m_restored);
}

void App::CallbackSystem::OnAfterWorldDetach()
{
    m_restored = false;

    std::unique_lock _(m_callbacksLock);

    for (auto it = m_callbacksByEvent.begin(); it != m_callbacksByEvent.end(); ++it)
    {
        auto& event = it.key();
        auto& entry = it.value();

        if (!entry)
        {
            continue;
        }

        if (!entry->empty())
        {
            auto callbacks = *entry;

            const auto erased = std::erase_if(callbacks, [](CallbackSystemHandlerPtr& aCallback) -> bool {
                return !aCallback->IsSticky() || !aCallback->IsRegistered();
            });

            if (!erased)
            {
                continue;
            }

            entry = Core::MakeShared<CallbackList>(std::move(callbacks));
        }

        if (entry->empty())
        {
            DeactivateEvent(event);
        }
    }
}

uint32_t App::CallbackSystem::OnBeforeGameSave(const Red::JobGroup& aJobGroup, void* a2)
{
    DispatchNativeEvent<GameSessionEvent>(SessionBeforeSaveEventName, m_pregame, m_restored);

    return 0;
}

void App::CallbackSystem::OnAfterGameSave()
{
    DispatchNativeEvent<GameSessionEvent>(SessionAfterSaveEventName, m_pregame, m_restored);
}

void App::CallbackSystem::OnGameLoad(const Red::JobGroup& aJobGroup, bool& aSuccess, void* aStream)
{
    m_restored = true;
}

bool App::CallbackSystem::OnGameRestored()
{
    DispatchNativeEvent<GameSessionEvent>(SessionReadyEventName, m_pregame, m_restored);

    return true;
}

void App::CallbackSystem::OnGamePrepared()
{
    DispatchNativeEvent<GameSessionEvent>(SessionStartEventName, m_pregame, m_restored);
}

void App::CallbackSystem::OnGamePaused()
{
    DispatchNativeEvent<GameSessionEvent>(SessionPauseEventName, m_pregame, m_restored);
}

void App::CallbackSystem::OnGameResumed()
{
    DispatchNativeEvent<GameSessionEvent>(SessionResumeEventName, m_pregame, m_restored);
}

Red::Handle<App::CallbackSystemHandler> App::CallbackSystem::RegisterCallback(
    Red::CName aEventName, const Red::Handle<Red::IScriptable>& aContext, Red::CName aFunction,
    Red::Optional<bool> aSticky, Red::CStackFrame* aFrame)
{
    MapEventName(aEventName);

    ActivateEvent(aEventName);

    Red::CName eventType;
    {
        std::shared_lock _(m_callbacksLock);
        const auto& eventIt = m_supportedEvents.find(aEventName);
        if (eventIt != m_supportedEvents.end())
        {
            eventType = eventIt.value();
        }
    }

    auto handler = Red::MakeHandle<CallbackSystemHandler>(eventType, aContext, aFunction);
    if (aSticky || (aFrame && aFrame->context && Red::IsInstanceOf<ScriptableService>(aFrame->context)))
    {
        handler->SetLifetime(CallbackLifetime::Forever);
    }

    {
        std::unique_lock _(m_callbacksLock);
        auto& entry = m_callbacksByEvent[aEventName];

        auto callbacks = entry ? *entry : CallbackList{};
        callbacks.push_back(handler);

        entry = Core::MakeShared<CallbackList>(std::move(callbacks));
    }

    return handler;
}

Red::Handle<App::CallbackSystemHandler> App::CallbackSystem::RegisterStaticCallback(
    Red::CName aEventName, Red::CName aContext, Red::CName aFunction,
    Red::Optional<bool> aSticky, Red::CStackFrame* aFrame)
{
    MapEventName(aEventName);

    ActivateEvent(aEventName);

    Red::CName eventType;
    {
        std::shared_lock _(m_callbacksLock);
        const auto& eventIt = m_supportedEvents.find(aEventName);
        if (eventIt != m_supportedEvents.end())
        {
            eventType = eventIt.value();
        }
    }

    auto handler = Red::MakeHandle<CallbackSystemHandler>(eventType, aContext, aFunction);
    if (aSticky || (aFrame && aFrame->context && Red::IsInstanceOf<ScriptableService>(aFrame->context)))
    {
        handler->SetLifetime(CallbackLifetime::Forever);
    }

    {
        std::unique_lock _(m_callbacksLock);
        auto& entry = m_callbacksByEvent[aEventName];

        auto callbacks = entry ? *entry : CallbackList{};
        callbacks.push_back(handler);

        entry = Core::MakeShared<CallbackList>(std::move(callbacks));
    }

    return handler;
}

void App::CallbackSystem::UnregisterCallback(Red::CName aEventName, const Red::Handle<Red::IScriptable>& aContext,
                                             Red::Optional<Red::CName> aFunction)
{
    MapEventName(aEventName);

    std::unique_lock _(m_callbacksLock);
    const auto& it = m_callbacksByEvent.find(aEventName);

    if (it == m_callbacksByEvent.end())
    {
        return;
    }

    auto& entry = it.value();

    if (!entry || entry->empty())
    {
        return;
    }

    auto callbacks = *entry;
    size_t erased;

    if (aFunction.IsEmpty())
    {
        erased = std::erase_if(callbacks, [&aContext](CallbackSystemHandlerPtr& aHandler) -> bool {
            return aHandler->IsSameContext(aContext);
        });
    }
    else
    {
        erased = std::erase_if(callbacks, [&aContext, &aFunction](CallbackSystemHandlerPtr& aHandler) -> bool {
            return aHandler->IsSameCallback(aContext, aFunction);
        });
    }

    if (!erased)
    {
        return;
    }

    entry = Core::MakeShared<CallbackList>(std::move(callbacks));

    if (entry->empty())
    {
        DeactivateEvent(aEventName);
    }
}

void App::CallbackSystem::UnregisterStaticCallback(Red::CName aEventName, Red::CName aContext,
                                                   Red::Optional<Red::CName> aFunction)
{
    MapEventName(aEventName);

    std::unique_lock _(m_callbacksLock);
    const auto& it = m_callbacksByEvent.find(aEventName);

    if (it == m_callbacksByEvent.end())
    {
        return;
    }

    auto& entry = it.value();

    if (!entry || entry->empty())
    {
        return;
    }

    auto callbacks = *entry;
    size_t erased;

    if (aFunction.IsEmpty())
    {
        erased = std::erase_if(callbacks, [&aContext](CallbackSystemHandlerPtr& aHandler) -> bool {
            return aHandler->IsSameContext(aContext);
        });
    }
    else
    {
        erased = std::erase_if(callbacks, [&aContext, &aFunction](CallbackSystemHandlerPtr& aHandler) -> bool {
            return aHandler->IsSameCallback(aContext, aFunction);
        });
    }

    if (!erased)
    {
        return;
    }

    entry = Core::MakeShared<CallbackList>(std::move(callbacks));

    if (entry->empty())
    {
        DeactivateEvent(aEventName);
    }
}

void App::CallbackSystem::MapEventName(Red::CName& aEventName)
{
    const auto& mappingIt = m_eventMappings.find(aEventName);
    if (mappingIt != m_eventMappings.end())
    {
        aEventName = mappingIt.value();
    }
}

void App::CallbackSystem::ActivateEvent(Red::CName aEventName)
{
    const auto& controllerIt = m_eventControllers.find(aEventName);
    if (controllerIt != m_eventControllers.end())
    {
        controllerIt.value()->ActivateEvent(aEventName);
    }
}

void App::CallbackSystem::DeactivateEvent(Red::CName aEventName)
{
    const auto& controllerIt = m_eventControllers.find(aEventName);
    if (controllerIt != m_eventControllers.end())
    {
        controllerIt.value()->DeactivateEvent(aEventName);
    }
}

void App::CallbackSystem::FireCallbacks(const Red::Handle<CallbackSystemEvent>& aEvent)
{
    CallbackListPtr entry;
    {
        std::shared_lock _(m_callbacksLock);
        const auto& it = m_callbacksByEvent.find(aEvent->eventName);

        if (it == m_callbacksByEvent.end())
        {
            return;
        }

        entry = it.value();
    }

    if (entry && !entry->empty())
    {
        for (const auto& callback : *entry)
        {
            (*callback)(aEvent);
        }
    }
}

bool App::CallbackSystem::RegisterEvent(Red::CName aEventName, Red::Optional<Red::CName> aEventType)
{
    std::unique_lock _(m_callbacksLock);

    const auto& eventIt = m_supportedEvents.find(aEventName);
    if (eventIt != m_supportedEvents.end() && eventIt.value())
    {
        return false;
    }

    if (!aEventType)
    {
        aEventType = aEventName;
    }

    if (!Red::GetClass(aEventType))
    {
        return false;
    }

    m_supportedEvents.insert_or_assign(aEventName, aEventType);

    return true;
}

void App::CallbackSystem::DispatchEvent(const Red::Handle<CallbackSystemEvent>& aEvent)
{
    aEvent->SetEventName(aEvent->GetType()->name);
    FireCallbacks(aEvent);
}

void App::CallbackSystem::DispatchEventAs(Red::CName aEventName, const Red::Handle<CallbackSystemEvent>& aEvent)
{
    aEvent->SetEventName(aEventName);
    FireCallbacks(aEvent);
}

bool App::CallbackSystem::IsRestored() const
{
    return m_restored;
}

bool App::CallbackSystem::IsPreGame() const
{
    return m_pregame;
}

Red::Handle<App::CallbackSystem> App::CallbackSystem::Get()
{
    static const auto s_instance = Red::MakeHandle<CallbackSystem>();
    return s_instance;
}
