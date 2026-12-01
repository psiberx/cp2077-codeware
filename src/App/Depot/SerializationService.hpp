#pragma once

#include "App/Shared/ResourcePathRegistry.hpp"
#include "Core/Foundation/Feature.hpp"
#include "Core/Hooking/HookingAgent.hpp"

namespace App
{
class SerializationService
    : public Core::Feature
    , public Core::HookingAgent
{
protected:
    void OnBootstrap() override;

    static inline Core::SharedPtr<ResourcePathRegistry> s_pathRegistry;
};
}
