#pragma once

#include "Red/EntitySpawner.hpp"

namespace Red
{
enum class EntityAction : uint8_t
{
    Undefined = 0,
    Attach = 1,
    Detach = 2,
    Dispose = 3,
};

struct RuntimeSystemEntityAttachRequest
{
    RuntimeSystemEntityAttachRequest()
        : unk30(0)
        , unk32()
    {
    }

    RuntimeSystemEntityAttachRequest(Handle<Entity> aEntity)
        : entity(std::move(aEntity))
        , unk30(0)
        , unk32()
    {
    }

    Handle<Entity> entity;       // 00
    Handle<ISerializable> unk10; // 10
    Handle<ISerializable> unk20; // 20
    uint16_t unk30;              // 30
    uint8_t unk32[0x40 - 0x32];  // 32
};
RED4EXT_ASSERT_SIZE(RuntimeSystemEntityAttachRequest, 0x40);
RED4EXT_ASSERT_OFFSET(RuntimeSystemEntityAttachRequest, entity, 0x0);
}

namespace Raw::RuntimeScene
{
using Weather = Core::OffsetPtr<0x280, Red::Handle<Red::worldRuntimeSystemWeather>>;
}

namespace Raw::WeatherScriptInterface
{
using System = Core::OffsetPtr<0x40, Red::worldRuntimeSystemWeather*>;
}

namespace Raw::RuntimeSystemEntity
{
using Scene = Core::OffsetPtr<0x48, void*>;
using Spawner = Core::OffsetPtr<0x58, Red::EntitySpawner*>;

constexpr auto DetachEntity = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemEntity_DetachEntity,
    /* type = */ void (*)(Red::world::RuntimeSystemEntity* aSystem,
                          const Red::Handle<Red::Entity>& aEntity,
                          uint16_t aReason)>();
}

namespace Raw::EntityScene
{
using Locked = Core::OffsetPtr<0x229F64, uint32_t>;

constexpr auto ScheduleEntityAction = Core::RawFunc<
    /* addr = */ Red::AddressLib::EntityScene_ScheduleEntityAction,
    /* type = */ void (*)(void* aScene, const Red::Handle<Red::Entity>& aEntity, Red::EntityAction aAction)>();
}

namespace Raw::RuntimeSystemWeather
{
using ForceWeather = Core::OffsetPtr<0x84, bool>;
using ForcedStateIndex = Core::OffsetPtr<0x88, uint32_t>;
using CycleWeather = Core::OffsetPtr<0x8C, bool>;
using CurrentStateIndex = Core::OffsetPtr<0x90, uint32_t>;
using CurrentSource = Core::OffsetPtr<0x98, Red::CName>;
using PreviouseStateIndex = Core::OffsetPtr<0xB8, uint32_t>;
using EnvironmentSystem = Core::OffsetPtr<0x60, Red::worldRuntimeSystemEnvironment*>;

constexpr auto SetWeatherByName = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemWeather_SetWeatherByName,
    /* type = */ bool (*)(Red::worldRuntimeSystemWeather* aSystem, Red::CName aWeather, Red::CName aSource,
                          float aBlendTime, uint32_t a5, uint32_t aPriority)>();

constexpr auto SetWeatherByIndex = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemWeather_SetWeatherByIndex,
    /* type = */ bool (*)(Red::worldRuntimeSystemWeather* aSystem, uint32_t aIndex, Red::CName aSource,
                          float aBlendTime, uint32_t a5, uint32_t aPriority, bool aNotify)>();

constexpr auto GetWeatherStateByIndex = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeSystemWeather_GetWeatherStateByIndex,
    /* type = */ void* (*)(Red::worldRuntimeSystemWeather * aSystem, Red::Handle<Red::worldWeatherState>& aOut,
                           uint32_t aIndex)>();
}

namespace Raw::RuntimeSystemEnvironment
{
using EnvironmentDefinition = Core::OffsetPtr<0x120, Red::Handle<Red::worldEnvironmentDefinition>>;
}

namespace Raw::RuntimeEntityRegistry
{
constexpr auto RegisterEntity = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeEntityRegistry_RegisterEntity,
    /* type = */ void (*)(Red::world::RuntimeEntityRegistry* aSystem, Red::Entity* aEntity)>();

constexpr auto UnregisterEntity = Core::RawFunc<
    /* addr = */ Red::AddressLib::RuntimeEntityRegistry_UnregisterEntity,
    /* type = */ void (*)(Red::world::RuntimeEntityRegistry* aSystem, Red::Entity* aEntity)>();
}