#pragma once

#include "Red/InkCore.hpp"

namespace App
{
struct inkTextureAtlasEx : Red::inkTextureAtlas
{
    static Red::Handle<Red::inkTextureAtlas> FromPNG(const Red::CString& aPath)
    {
        // TODO: Sandboxing

        return Red::CreateDynamicAtlasFromPNG(aPath);
    }
};
}

RTTI_EXPAND_CLASS(Red::inkTextureAtlas, App::inkTextureAtlasEx, {
    RTTI_METHOD(FromPNG);
});
