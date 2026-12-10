#pragma once

#include "App/Callback/CallbackSystem.hpp"
#include "App/Callback/CallbackSystemController.hpp"
#include "App/Callback/Events/ResourceEvent.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Red/Shared/Serialization.hpp"

namespace App
{
class ResourcePostLoadHook
    : public CallbackSystemController
    , public Core::HookingAgent
{
public:
    constexpr static auto EventName = Red::CName("Resource/PostLoad");
    constexpr static auto DeprecatedEventName = Red::CName("Resource/Ready");

    Core::Map<Red::CName, Red::CName> GetEvents() override
    {
        return {{EventName, Red::GetTypeName<ResourceEvent>()}};
    }

    Core::Map<Red::CName, Red::CName> GetMappings() override
    {
        return {{DeprecatedEventName, EventName}};
    }

protected:
    bool OnActivateHook() override
    {
        return IsHooked<Raw::BinaryLoaderAsyncContext::WaitForPostLoadJob>() ||
               HookWrap<Raw::BinaryLoaderAsyncContext::WaitForPostLoadJob>(&OnPostLoadFinished);
    }

    bool OnDeactivateHook() override
    {
        return !IsHooked<Raw::BinaryLoaderAsyncContext::WaitForPostLoadJob>() ||
               Unhook<Raw::BinaryLoaderAsyncContext::WaitForPostLoadJob>();
    }

    static void OnPostLoadFinished(Red::BinaryLoaderJobHandler aOriginalJobHandler,
                                   Red::BinaryLoaderJobPayload* aJobPayload, const Red::JobGroup& aJobGroup)
    {
        Red::JobQueue jobQueue{aJobGroup};
        jobQueue.Dispatch([aJobPayload](const Red::JobGroup& aJobGroup) {
            if (!aJobPayload->context->result.roots.IsEmpty())
            {
                for (const auto& serializable : aJobPayload->context->result.roots)
                {
                    if (const auto& resource = Red::Cast<Red::CResource>(serializable))
                    {
                        CallbackSystem::Get()->DispatchNativeEvent<ResourceEvent>(EventName, resource, aJobGroup);
                    }
                }
            }
        });
        jobQueue.Dispatch([aOriginalJobHandler, aJobPayload](const Red::JobGroup& aJobGroup) {
            aOriginalJobHandler(aJobPayload, aJobGroup);
        });
    }
};
}
