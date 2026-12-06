#pragma once

#include "Red/Shared/Image.hpp"

namespace App
{
struct DynamicTextureEx : Red::DynamicTexture
{
    static Red::Handle<Red::DynamicTexture> FromPNG(const Red::CString& aPath)
    {
        // TODO: Sandboxing

        return Red::CreateDynamicTextureFromPNG(aPath);
    }
};
}

RTTI_EXPAND_CLASS(Red::DynamicTexture, App::DynamicTextureEx, {
    RTTI_METHOD(FromPNG);
});
