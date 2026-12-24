#pragma once

#include "Red/Shared/ScriptBundle.hpp"

namespace Raw::CClass
{
constexpr auto CreateInstance = Core::RawFunc<
    /* addr = */ Red::AddressLib::CClass_CreateInstance,
    /* type = */ void* (*)(Red::CClass* aClass, uint32_t aSize, bool aZeroMemory)>();

constexpr auto WritePropertyList = Core::RawFunc<
    /* addr = */ Red::AddressLib::CClass_WritePropertyList,
    /* type = */ bool (*)(Red::CClass* aClass, Red::ISerializable* aParent, Red::IFile* aStream, void* aData,
                          void* aDefaultData, Red::CClass* aDefaultClass)>();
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