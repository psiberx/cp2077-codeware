#pragma once

#include "Red/Shared/Entity.hpp"

namespace Red
{
struct EntitySpawner;

struct EntitySpawnServiceToken
{
    using AllocatorType = Memory::EngineAllocator;

     ~EntitySpawnServiceToken();

    uint64_t unk00;        // 00
    uint64_t unk10;        // 08
    Handle<Entity> entity; // 10
    bool detached;         // 20
    bool failed;           // 21
    bool aborted;          // 22
};
RED4EXT_ASSERT_SIZE(EntitySpawnServiceToken, 0x28);
RED4EXT_ASSERT_OFFSET(EntitySpawnServiceToken, entity, 0x10);
RED4EXT_ASSERT_OFFSET(EntitySpawnServiceToken, failed, 0x21);

using EntitySpawnerCallback = FlexCallback<void (*)(const SharedPtr<EntitySpawnServiceToken>&)>;

struct EntitySpawnerRequest
{
    ResourcePath templatePath;      // 00
    WorldTransform transform;       // 10
    EntityID entityID;              // 30
    CName appearanceName;           // 38
    uint64_t unk40;                 // 40
    EntitySpawnerCallback callback; // 48
    bool detached;                  // 78
    bool dissolve;                  // 79
    uint8_t unk7A[0xE1 - 0x7A];     // 7A
    uint8_t priority{1};            // E1
    uint8_t unkE2;                  // E2
};
RED4EXT_ASSERT_SIZE(EntitySpawnerRequest, 0xF0);
RED4EXT_ASSERT_OFFSET(EntitySpawnerRequest, transform, 0x10);
RED4EXT_ASSERT_OFFSET(EntitySpawnerRequest, entityID, 0x30);
RED4EXT_ASSERT_OFFSET(EntitySpawnerRequest, callback, 0x48);
RED4EXT_ASSERT_OFFSET(EntitySpawnerRequest, detached, 0x78);
RED4EXT_ASSERT_OFFSET(EntitySpawnerRequest, priority, 0xE1);

struct EntitySpawner
{
    SharedPtr<EntitySpawnServiceToken> SpawnEntity(const EntitySpawnerRequest& aRequest);
};
}

namespace Raw::EntitySpawner
{
constexpr auto SpawnEntity = Core::RawFunc<
    /* addr = */ Red::AddressLib::EntitySpawner_SpawnEntity,
    /* type = */ void* (*)(Red::EntitySpawner* aSpawner,
                           Red::SharedPtr<Red::EntitySpawnServiceToken>& aToken,
                           const Red::EntitySpawnerRequest& aRequest)>();
}

namespace Red
{
inline EntitySpawnServiceToken::~EntitySpawnServiceToken()
{
    if (entity && static_cast<uint8_t>(entity->status) - 2 <= 3u)
    {
        Raw::Entity::Dispose(entity);
    }
}

inline SharedPtr<EntitySpawnServiceToken> EntitySpawner::SpawnEntity(const EntitySpawnerRequest& aRequest)
{
    SharedPtr<EntitySpawnServiceToken> token;
    Raw::EntitySpawner::SpawnEntity(this, token, aRequest);
    return token;
}
}
