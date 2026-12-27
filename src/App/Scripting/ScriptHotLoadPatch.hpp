#pragma once

#include "Core/Foundation/Feature.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Red/Shared/ScriptBinder.hpp"

namespace Raw::RTTISystem
{
constexpr auto ClearScriptedGlobalFunctions = Core::RawFunc<
    /* addr = */ 2553419281UL, // symbol: rtti::TypeSystemImpl::ClearScriptedGlobalFunctions
    /* type = */ void (*)(Red::CRTTISystem* aSystem)>();
}

namespace Raw::CClass
{
constexpr auto ClearScriptData = Core::RawFunc<
    /* addr = */ 837947027UL, // symbol: rtti::ClassType::ClearScriptData
    /* type = */ void (*)(Red::CClass* aClass)>();
}

namespace Raw::CScriptSnapshot
{
constexpr auto CaptureScriptData = Core::RawFunc<
    /* addr = */ 3897040892UL, // symbol: CScriptSnapshot::CaptureScriptData
    /* type = */ void (*)(void* aSnapshot, const Red::DynArray<Red::IScriptable>& aObjects)>();
}

namespace Raw::IFunction
{
constexpr auto GetFunctionHash = Core::RawFunc<
    /* addr = */ 889523880UL, // symbol: rtti::Function::GetFunctionHash
    /* type = */ uint64_t (*)(Red::CBaseFunction* aFunc)>();
}

namespace Red
{
template<typename T>
struct DynArrayRaw
{
    T* entries;        // 00
    uint32_t capacity; // 08
    uint32_t size;     // 0C
};
RED4EXT_ASSERT_SIZE(DynArrayRaw<void*>, sizeof(DynArray<void*>));
}

namespace App
{
class ScriptHotLoadPatch
    : public Core::Feature
    , public Core::HookingAgent
{
protected:
    void OnRegister() override
    {
        Hook<Raw::RTTISystem::ClearScriptedGlobalFunctions>(&OnClearScriptedGlobalFunctions).OrThrow();
        Hook<Raw::CClass::ClearScriptData>(&OnClearClassScriptData).OrThrow();
        HookBefore<Raw::ScriptBinder::CreateFunctions>(&OnBeforeBindFunctions).OrThrow();
        HookBefore<Raw::CScriptSnapshot::CaptureScriptData>(&OnBeforeCaptureScriptData).OrThrow();
    }

    static void OnClearScriptedGlobalFunctions(Red::CRTTISystem* aSystem)
    {
        Red::DynArray<Red::CBaseFunction*> globalFuncs;
        aSystem->GetGlobalFunctions(globalFuncs);

        for (const auto& func : globalFuncs)
        {
            if (IsScriptModFunction(func))
            {
                DeactivateFunctionCode(func);

                if (IsPatchFunction(func))
                {
                    aSystem->funcs.Remove(func->fullName);
                    aSystem->funcsByHash.Remove(func->shortName);
                    aSystem->funcsByHash.Remove(Raw::IFunction::GetFunctionHash(func));
                }
            }

            DeactivateFunctionPatches(func);
        }
    }

    static void OnClearClassScriptData(Red::CClass* aClass)
    {
        {
            auto* memberFuncs = reinterpret_cast<Red::DynArrayRaw<Red::CBaseFunction>*>(&aClass->funcs);
            auto* staticFuncs = reinterpret_cast<Red::DynArrayRaw<Red::CBaseFunction>*>(&aClass->staticFuncs);
            const auto numMemberFuncs = memberFuncs->size;
            const auto numStaticFuncs = staticFuncs->size;

            memberFuncs->size = 0;
            staticFuncs->size = 0;

            Raw::CClass::ClearScriptData(aClass);

            memberFuncs->size = numMemberFuncs;
            staticFuncs->size = numStaticFuncs;
        }

        for (auto i = static_cast<int32_t>(aClass->funcs.Size()) - 1; i >= 0; --i)
        {
            const auto func = aClass->funcs[i];
            if (IsScriptModFunction(func))
            {
                DeactivateFunctionCode(func);

                if (IsPatchFunction(func))
                {
                    aClass->funcs.RemoveAt(i);
                }
            }

            DeactivateFunctionPatches(func);
        }

        for (auto i = static_cast<int32_t>(aClass->staticFuncs.Size()) - 1; i >= 0; --i)
        {
            const auto func = aClass->staticFuncs[i];
            if (IsScriptModFunction(func))
            {
                DeactivateFunctionCode(func);

                if (IsPatchFunction(func))
                {
                    aClass->staticFuncs.RemoveAt(i);
                }
            }

            DeactivateFunctionPatches(func);
        }

        // for (auto i = static_cast<int32_t>(aClass->listeners.Size()) - 1; i >= 0; --i)
        // {
        //     if (aClass->listeners[i].isScripted)
        //     {
        //         aClass->listeners.RemoveAt(i);
        //     }
        // }
    }

    static void OnBeforeBindFunctions(Red::ScriptBinder* aBinder, Red::DynArray<Red::ScriptDefinition*>& aDefinitions,
                                      Red::ScriptReport& aReport)
    {
        auto rtti = aBinder->rtti;

        if (!rtti->GetFunction("InitializeScripts;"))
        {
            return;
        }

        for (auto& definition : aDefinitions)
        {
            if (definition->IsImported() || definition->GetType() != Red::EScriptDefinition::Function)
            {
                continue;
            }

            auto scriptFunc = reinterpret_cast<Red::ScriptFunction*>(definition);

            if (!scriptFunc->rttiFunc)
            {
                ResolveExactFunction(scriptFunc, rtti);
            }
        }
    }

    static void OnBeforeCaptureScriptData()
    {
        Red::DynArray<Red::CClass*> classes;
        Red::CRTTISystem::Get()->GetClasses(nullptr, classes);

        for (auto& cls : classes)
        {
            if (cls->flags.isNative)
            {
                for (auto& prop : cls->props)
                {
                    if (prop->flags.isScripted && !prop->flags.inValueHolder)
                    {
                        prop->flags.inValueHolder = true;
                    }
                }
            }
        }
    }

    static bool IsScriptModFunction(Red::CBaseFunction* aFunc)
    {
        return !aFunc->flags.isNative && aFunc->flags.isMod;
    }

    static bool IsPatchFunction(Red::CBaseFunction* aFunc)
    {
        return aFunc->flags.isPatch;
    }

    static void DeactivateFunctionCode(Red::CBaseFunction* aFunc)
    {
        aFunc->bytecode.bytecode.buffer.Clear();
        aFunc->patchType = 0;
        aFunc->original = nullptr;
    }

    static void DeactivateFunctionPatches(Red::CBaseFunction* aFunc)
    {
        aFunc->flags.isPatch = false;
        aFunc->wrappers.Clear();
        aFunc->replacers.Clear();
    }

    static void ResolveExactFunction(Red::ScriptFunction* aScriptFunc, Red::CRTTISystem* aRtti,
                                     Red::CClass* aRttiClass = nullptr)
    {
        if (!aRttiClass)
        {
            if (aScriptFunc->parent)
            {
                aRttiClass = aScriptFunc->parent->rttiClass;

                if (!aRttiClass)
                {
                    aRttiClass = aRtti->GetClass(aScriptFunc->parent->name);

                    if (!aRttiClass)
                    {
                        return;
                    }
                }
            }
            else
            {
                aScriptFunc->rttiFunc = aRtti->GetFunction(aScriptFunc->name);
                return;
            }
        }

        if (aScriptFunc->flags.isStatic)
        {
            for (auto rttiFunc : aRttiClass->staticFuncs)
            {
                if (rttiFunc->fullName == aScriptFunc->name)
                {
                    aScriptFunc->rttiFunc = rttiFunc;
                    return;
                }
            }

            std::string fullName;
            fullName.append(aRttiClass->name.ToString());
            fullName.append("::");
            fullName.append(aScriptFunc->name.ToString());

            aScriptFunc->rttiFunc = aRtti->GetFunction(fullName.c_str());
        }
        else
        {
            for (auto rttiFunc : aRttiClass->funcs)
            {
                if (rttiFunc->fullName == aScriptFunc->name)
                {
                    aScriptFunc->rttiFunc = rttiFunc;
                    return;
                }
            }
        }
    }
};
}
