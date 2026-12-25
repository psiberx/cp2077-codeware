#pragma once

#include "App/Resource/PackageBuffer.hpp"

namespace App
{
struct EntityInstanceDataEx : Red::entEntityInstanceData
{
    Red::Handle<PackageBufferWrapper> GetCompiledData()
    {
        return Red::MakeHandle<PackageBufferWrapper>(Red::ToHandle(this), buffer);
    }
};
}

RTTI_EXPAND_CLASS(Red::entEntityInstanceData, App::EntityInstanceDataEx, {
    RTTI_METHOD(GetCompiledData);
});