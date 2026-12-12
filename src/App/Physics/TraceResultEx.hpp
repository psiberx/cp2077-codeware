#pragma once

#include "Red/Shared/Physics.hpp"

namespace App
{
struct TraceResultEx : Red::TraceResult
{
    Red::Handle<Red::ISerializable> GetHitObject()
    {
        for (uint32_t i = 0; i < 2; ++i)
        {
            auto object = Raw::PhysicsProxy::GetHitObject(proxyID, i);

            if (object)
            {
                return object;
            }
        }

        return {};
    }

    Red::Handle<Red::Entity> GetHitEntity()
    {
        for (uint32_t i = 0; i < 2; ++i)
        {
            auto object = Raw::PhysicsProxy::GetHitObject(proxyID, i);

            if (auto& entity = Red::Cast<Red::Entity>(object))
            {
                return entity;
            }
        }

        return {};
    }
};
}

RTTI_EXPAND_CLASS(Red::TraceResult, App::TraceResultEx, {
    RTTI_METHOD(GetHitObject);
    RTTI_METHOD(GetHitEntity);
});
