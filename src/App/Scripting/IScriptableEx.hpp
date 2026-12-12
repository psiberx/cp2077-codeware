#pragma once

#include "Red/Shared/ISerializable.hpp"

namespace App
{
struct IScriptableEx : Red::IScriptable
{
    Red::Handle<Red::IScriptable> Clone()
    {
        return Red::CopyObject(Red::ToHandle(this));
    }
};
}

RTTI_EXPAND_CLASS(Red::IScriptable, App::IScriptableEx, {
    RTTI_METHOD(Clone);
});
