#pragma once

#include "Red/Scripting.hpp"

namespace App
{
struct ISerializableEx : Red::ISerializable
{
    Red::CName GetClassName()
    {
        return GetNativeType()->name;
    }

    bool IsA(Red::CName aClassName)
    {
        return GetNativeType()->IsA(Red::GetClass(aClassName));
    }

    bool IsExactlyA(Red::CName aClassName)
    {
        return GetNativeType()->name == aClassName;
    }

    Red::Handle<Red::ISerializable> Clone()
    {
        return Red::CopyObject(Red::ToHandle(this));
    }

    void ProcessPostLoad(Red::Optional<bool> aDisablePreInitialization)
    {
        PostLoad({aDisablePreInitialization});
    }
};
}

RTTI_EXPAND_CLASS(Red::ISerializable, App::ISerializableEx, {
    RTTI_METHOD(GetClassName, "GetClassName");
    RTTI_METHOD(IsA);
    RTTI_METHOD(IsExactlyA);
    RTTI_METHOD(Clone);
    RTTI_METHOD(ProcessPostLoad);
});
