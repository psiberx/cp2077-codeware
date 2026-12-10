#pragma once

#include "App/Callback/CallbackSystem.hpp"
#include "App/Callback/CallbackSystemController.hpp"
#include "App/Callback/Events/EntityComponentEvent.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Red/Shared/Entity.hpp"

namespace App
{
class ComponentScriptToggleHook
    : public CallbackSystemController
    , public Core::HookingAgent
{
public:
    constexpr static auto EventName = Red::CName("Component/Toggle");

    Core::Map<Red::CName, Red::CName> GetEvents() override
    {
        return {{EventName, Red::GetTypeName<EntityComponentEvent>()}};
    }

protected:
    bool OnActivateHook() override
    {
        return IsHooked<Raw::IComponent::ScriptToggle>() || HookAfter<Raw::IComponent::ScriptToggle>(&OnToggleComponent);
    }

    bool OnDeactivateHook() override
    {
        return !IsHooked<Raw::IComponent::ScriptToggle>() || Unhook<Raw::IComponent::ScriptToggle>();
    }

    static void OnToggleComponent(Red::IComponent* aComponent, Red::CStackFrame*, void*, Red::IType*)
    {
        if (aComponent->owner)
        {
            CallbackSystem::Get()->DispatchNativeEvent<EntityComponentEvent>(
                EventName, Red::AsWeakHandle(aComponent->owner), Red::AsWeakHandle(aComponent));
        }
    }
};
}
