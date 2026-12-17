#pragma once

#include "App/Utils/FileSystem.hpp"
#include "Red/Shared/Image.hpp"

namespace App
{
struct DynamicTextureEx : Red::DynamicTexture
{
    static Red::Handle<Red::DynamicTexture> FromPNG(const Red::CString& aPath)
    {
        const auto absolutePath = ResolveGamePath(aPath.c_str());

        if (absolutePath.empty())
        {
            return {};
        }

        return Red::CreateDynamicTextureFromPNG(absolutePath.string());
    }
};
}

RTTI_EXPAND_CLASS(Red::DynamicTexture, App::DynamicTextureEx, {
    RTTI_METHOD(FromPNG);
});
