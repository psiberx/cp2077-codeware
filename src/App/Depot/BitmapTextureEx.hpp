#pragma once

#include "Red/Shared/Image.hpp"

namespace App
{
struct BitmapTextureEx : Red::CBitmapTexture
{
    static Red::Handle<Red::CBitmapTexture> FromPNG(const Red::CString& aPath)
    {
        // TODO: Sandboxing

        return Red::CreateBitmapTextureFromPNG(aPath);
    }
};
}

RTTI_EXPAND_CLASS(Red::CBitmapTexture, App::BitmapTextureEx, {
    RTTI_METHOD(FromPNG);
});