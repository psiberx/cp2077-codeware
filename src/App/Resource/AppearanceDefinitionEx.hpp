#pragma once

#include "App/Resource/PackageBuffer.hpp"

namespace App
{
struct AppearanceDefinitionEx : Red::appearanceAppearanceDefinition
{
    static Red::Handle<PackageBufferWrapper> GetCompiledData(
        const Red::Handle<Red::appearanceAppearanceDefinition>& aSelf)
    {
        if (!aSelf)
        {
            return {};
        }

        return Red::MakeHandle<PackageBufferWrapper>(aSelf, aSelf->compiledData, aSelf->compiledDataHeader);
    }
};
}

RTTI_EXPAND_CLASS(Red::appearanceAppearanceDefinition, App::AppearanceDefinitionEx, {
    RTTI_METHOD(GetCompiledData);
});