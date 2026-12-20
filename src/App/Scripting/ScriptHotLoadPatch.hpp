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
        HookAfter<Raw::ScriptBinder::BindModdedScripts>(&OnAfterBindModdedScripts).OrThrow();
        HookAfter<Raw::ScriptBinder::BindBaseScripts>(&OnAfterBindBaseScripts).OrThrow();
    }

    static void OnClearScriptedGlobalFunctions(Red::CRTTISystem* aSystem)
    {
        Red::DynArray<Red::CBaseFunction*> globalFuncs;
        aSystem->GetGlobalFunctions(globalFuncs);

        for (const auto& func : globalFuncs)
        {
            if (IsScriptModFunction(func))
            {
                DeactivateFunction(func);
            }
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
                DeactivateFunction(func);
            }
        }

        for (auto i = static_cast<int32_t>(aClass->staticFuncs.Size()) - 1; i >= 0; --i)
        {
            const auto func = aClass->staticFuncs[i];
            if (IsScriptModFunction(func))
            {
                DeactivateFunction(func);
            }
        }

        // for (uint32_t i = aClass->listeners.Size(); i > 0; --i)
        // {
        //     if (aClass->listeners[i - 1].isScripted)
        //     {
        //         aClass->listeners.RemoveAt(i - 1);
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
                ResolveFunction(scriptFunc, rtti);
            }
        }
    }

    static void OnAfterBindBaseScripts(Red::ScriptBinder* aBinder, Red::ScriptBundle* aBundle,
                                       Red::ScriptReport& aReport, bool a4)
    {
        Core::Set<Red::CBaseFunction*> resolvedFuncs;
        CollectResolvedFunctions(aBundle, resolvedFuncs);

        DeactivateUnresolvedFunctions(resolvedFuncs);
    }

    static void OnAfterBindModdedScripts(Red::ScriptBinder* aBinder, Red::DynArray<Red::ModEnv*>& aModEnvs,
                                         Red::ScriptBundle* aRootBundle, Red::ScriptReport& aReport)
    {
        Core::Set<Red::CBaseFunction*> resolvedFuncs;
        CollectResolvedFunctions(aRootBundle, resolvedFuncs);

        for (const auto& modEnv : aModEnvs)
        {
            CollectResolvedFunctions(modEnv->bundle, resolvedFuncs);
        }

        DeactivateUnresolvedFunctions(resolvedFuncs);
    }

    static void ResolveFunction(Red::ScriptFunction* aScriptFunc, Red::CRTTISystem* aRtti,
                                Red::CClass* aRttiClass = nullptr)
    {
        if (!aRttiClass)
        {
            if (!aScriptFunc->parent)
            {
                aScriptFunc->rttiFunc = aRtti->GetFunction(aScriptFunc->name);

                if (aScriptFunc->rttiFunc)
                {
                    return;
                }

                if (!aScriptFunc->baseFunction || !aScriptFunc->baseFunction->parent)
                {
                    return;
                }

                aRttiClass = aScriptFunc->baseFunction->parent->rttiClass;

                if (!aRttiClass)
                {
                    aRttiClass = aRtti->GetClass(aScriptFunc->baseFunction->parent->name);

                    if (!aRttiClass)
                    {
                        return;
                    }
                }
            }
            else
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
        }

        for (auto rttiFunc : aRttiClass->funcs)
        {
            if (rttiFunc->fullName == aScriptFunc->name)
            {
                aScriptFunc->rttiFunc = rttiFunc;
                return;
            }
        }

        for (auto rttiFunc : aRttiClass->staticFuncs)
        {
            if (rttiFunc->fullName == aScriptFunc->name)
            {
                aScriptFunc->rttiFunc = rttiFunc;
                return;
            }
        }

        if (aScriptFunc->flags.isStatic)
        {
            std::string fullName;
            fullName.append(aRttiClass->name.ToString());
            fullName.append("::");
            fullName.append(aScriptFunc->name.ToString());

            aScriptFunc->rttiFunc = aRtti->GetFunction(fullName.c_str());

            if (aScriptFunc->rttiFunc)
            {
                return;
            }
        }

        if (aRttiClass->parent)
        {
            ResolveFunction(aScriptFunc, aRtti, aRttiClass->parent);
        }
    }

    static void CollectResolvedFunctions(const Red::ScriptBundle* aBundle,
                                         Core::Set<Red::CBaseFunction*>& aResolvedFuncs)
    {
        for (const auto& func : aBundle->globals)
        {
            if (!func->IsImported() && func->rttiFunc)
            {
                aResolvedFuncs.insert(func->rttiFunc);
            }
        }

        for (const auto& cls : aBundle->classes)
        {
            for (const auto& func : cls->functions)
            {
                if (!func->IsImported() && func->rttiFunc)
                {
                    aResolvedFuncs.insert(func->rttiFunc);
                }
            }
        }
    }

    static void DeactivateUnresolvedFunctions(const Core::Set<Red::CBaseFunction*>& aResolvedFuncs)
    {
        Red::DynArray<Red::CBaseFunction*> allFuncs;
        Red::CRTTISystem::Get()->GetClassFunctions(allFuncs);

        for (const auto& func : allFuncs)
        {
            if (!func->flags.isNative && !aResolvedFuncs.contains(func))
            {
                if (Red::IsSpecial(func))
                {
                    continue;
                }

                DeactivateFunction(func);
            }
        }
    }

    static void DeactivateFunction(Red::CBaseFunction* aFunc)
    {
        aFunc->bytecode.bytecode.buffer.Clear();
        aFunc->unkE8 = nullptr;
    }

    static bool IsScriptModFunction(Red::CBaseFunction* aFunc)
    {
        return !aFunc->flags.isNative && (aFunc->flags.b11 || aFunc->flags.b12 || aFunc->unkE8);
    }
};
}
