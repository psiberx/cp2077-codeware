#pragma once

#include "App/Utils/FileSystem.hpp"
#include "Red/Shared/Image.hpp"

namespace App
{
struct BitmapTextureEx : Red::CBitmapTexture
{
    static Red::Handle<Red::CBitmapTexture> FromPNG(const Red::CString& aPath)
    {
        const auto absolutePath = ResolveGamePath(aPath.c_str());

        if (absolutePath.empty())
        {
            return {};
        }

        return Red::CreateBitmapTextureFromPNG(absolutePath.string());
    }
};
}

RTTI_EXPAND_CLASS(Red::CBitmapTexture, App::BitmapTextureEx, {
    RTTI_METHOD(FromPNG);
});