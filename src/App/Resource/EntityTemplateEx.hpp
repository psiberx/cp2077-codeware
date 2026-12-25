#pragma once

#include "App/Resource/PackageBuffer.hpp"

namespace App
{
struct EntityTemplateEx : Red::entEntityTemplate
{
    Red::Handle<PackageBufferWrapper> GetCompiledData()
    {
        return Red::MakeHandle<PackageBufferWrapper>(Red::ToHandle(this), compiledData, compiledDataHeader);
    }
};
}

RTTI_EXPAND_CLASS(Red::entEntityTemplate, App::EntityTemplateEx, {
    RTTI_METHOD(GetCompiledData);
});