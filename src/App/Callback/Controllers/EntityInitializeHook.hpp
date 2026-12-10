#pragma once

#include "App/Callback/CallbackSystem.hpp"
#include "App/Callback/CallbackSystemController.hpp"
#include "App/Callback/Events/EntityLifecycleEvent.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Red/Puppet.hpp"
#include "Red/Shared/Entity.hpp"
#include "Red/Vehicle.hpp"

namespace App
{
class EntityInitializeHook
    : public CallbackSystemController
    , public Core::HookingAgent
{
public:
    constexpr static auto EventName = Red::CName("Entity/Initialize");

    Core::Map<Red::CName, Red::CName> GetEvents() override
    {
        return {{EventName, Red::GetTypeName<EntityLifecycleEvent>()}};
    }

protected:
    bool OnActivateHook() override
    {
        return IsHooked<Raw::Entity::Initialize>() || HookBefore<Raw::Entity::Initialize>(&OnInitialize);
    }

    bool OnDeactivateHook() override
    {
        return !IsHooked<Raw::Entity::Initialize>() || Unhook<Raw::Entity::Initialize>();
    }

    static void OnInitialize(Red::Entity* aEntity, Red::JobQueue& aJobQueue, Red::EntityInitializeRequest* aRequest)
    {
        if (aRequest->entityID)
        {
            Raw::Entity::EntityID::Set(aEntity, aRequest->entityID);
        }

        if (auto puppet = Red::Cast<Red::gamePuppetBase>(aEntity))
        {
            Raw::Entity::ResolveRecordID(aEntity, Raw::Puppet::RecordID::Ref(aEntity), aRequest->populationParam);
        }
        else if (auto vehicle = Red::Cast<Red::vehicleBaseObject>(aEntity))
        {
            Raw::Entity::ResolveRecordID(aEntity, Raw::Vehicle::RecordID::Ref(aEntity), aRequest->populationParam);
        }

        CallbackSystem::Get()->DispatchNativeEvent<EntityLifecycleEvent>(EventName, Red::AsWeakHandle(aEntity));
    }
};
}
