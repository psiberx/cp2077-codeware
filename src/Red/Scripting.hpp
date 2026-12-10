#pragma once

#include "Red/ScriptBundle.hpp"
#include "Red/Shared/Serialization.hpp"

namespace Raw::CClass
{
constexpr auto CreateInstance = Core::RawFunc<
    /* addr = */ RED4ext::Detail::AddressHashes::CClass_CreateInstance,
    /* type = */ Red::IScriptable* (*)(Red::CClass*, uint64_t, bool)>();
}

namespace Raw::ScriptValidator
{
constexpr auto Validate = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptValidator_Validate,
    /* type = */ bool (*)(void* aValidator, Red::ScriptBundle* aBundle, void* aReport)>();

constexpr auto ValidateProperty = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptValidator_ValidateProperty,
    /* type = */ bool (*)(void* aValidator, Red::ScriptProperty* aScriptProp, Red::CProperty* aNativeProp)>();

constexpr auto CompareType = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptValidator_CompareType,
    /* type = */ bool (*)(Red::CBaseRTTIType* aNativeType, Red::ScriptType* aScriptType)>();
}

namespace Raw::ScriptBundle
{
constexpr auto Destruct = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBundle_dtor,
    /* type = */ void (*)(Red::ScriptBundle* aBundle)>();
}

namespace Raw::ScriptOpCodes
{
using Handler = void(*)(Red::IScriptable*, Red::CStackFrame* aFrame, void* aRet, Red::CBaseRTTIType* aType);

constexpr uint8_t New = 48;
constexpr uint8_t Cast = 90;

constexpr auto Register = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptOpCodes_Register,
    /* type = */ void (*)()>();

constexpr auto Handlers = Core::RawPtr<
    /* addr = */ Red::AddressLib::ScriptOpCodes_Handlers,
    /* type = */ Handler>();

constexpr auto HandlerNew = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptOpCodes_Handlers_New,
    /* type = */ void (*)(Red::IScriptable*, Red::CStackFrame* aFrame, void* aRet, Red::CBaseRTTIType* aType)>();

constexpr auto HandlerCast = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptOpCodes_Handlers_Cast,
    /* type = */ void (*)(Red::IScriptable*, Red::CStackFrame* aFrame, void* aRet, Red::CBaseRTTIType* aType)>();
}

namespace Raw::ObjectTools
{
constexpr auto CopyObject = Core::RawFunc<
    /* addr = */ Red::AddressLib::ObjectTools_CopyObject,
    /* type = */ void* (*)(Red::Handle<Red::ISerializable> & aOut, Red::SavingContext& aContext)>();
}

namespace Red
{
inline Handle<IScriptable> CopyObject(const Handle<ISerializable>& aObject)
{
    SavingContext context{aObject};
    context.deepCopy = true;

    Handle<IScriptable> copy;
    Raw::ObjectTools::CopyObject(copy, context);

    return copy;
}
}
