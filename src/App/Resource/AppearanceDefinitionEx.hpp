#pragma once

#include "App/Resource/PackageBuffer.hpp"

namespace App
{
struct AppearanceDefinitionEx : Red::appearanceAppearanceDefinition
{
    Red::Handle<PackageBufferWrapper> GetCompiledData()
    {
        return Red::MakeHandle<PackageBufferWrapper>(Red::ToHandle(this), compiledData, compiledDataHeader);
    }
};
}

RTTI_EXPAND_CLASS(Red::appearanceAppearanceDefinition, App::AppearanceDefinitionEx, {
    RTTI_METHOD(GetCompiledData);
});