#pragma once

#include "App/Utils/FileSystem.hpp"
#include "Red/Shared/InkAtlas.hpp"

namespace App
{
struct inkTextureAtlasEx : Red::inkTextureAtlas
{
    static Red::Handle<Red::inkTextureAtlas> FromPNG(const Red::CString& aPath)
    {
        const auto absolutePath = ResolveGamePath(aPath.c_str());

        if (absolutePath.empty())
        {
            return {};
        }

        return Red::CreateDynamicAtlasFromPNG(absolutePath.string());
    }
};
}

RTTI_EXPAND_CLASS(Red::inkTextureAtlas, App::inkTextureAtlasEx, {
    RTTI_METHOD(FromPNG);
});
