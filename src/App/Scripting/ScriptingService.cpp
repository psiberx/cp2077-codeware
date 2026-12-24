#include "ScriptingService.hpp"
#include "App/Engine/CurveData.hpp"
#include "App/Environment.hpp"
#include "App/Resource/ResourceReference.hpp"
#include "App/Scripting/ScriptableServiceContainer.hpp"
#include "Red/GameFramework.hpp"
#include "Red/GameInstance.hpp"
#include "Red/Scripting.hpp"

namespace
{
constexpr auto ISerializableTypeName = Red::GetTypeName<Red::ISerializable>();
constexpr auto IScriptableTypeName = Red::GetTypeName<Red::IScriptable>();

constexpr auto ResourceWrapperName = Red::GetTypeName<App::ResourceWrapper>();
constexpr auto ResourceAsyncWrapperName = Red::GetTypeName<App::ResourceAsyncWrapper>();
constexpr auto ResourceScriptReferenceAlias = Red::CName(Red::redResourceReferenceScriptToken::ALIAS);
constexpr auto ResourceReferencePrefix = Red::GetTypePrefixStr<Red::ResourceReference>();
constexpr auto ResourceAsyncReferencePrefix = Red::GetTypePrefixStr<Red::ResourceAsyncReference>();

constexpr auto CurveDataWrapperFloatName = Red::GetTypeName<App::CurveDataWrapper<float>>();
constexpr auto CurveDataWrapperVector2Name = Red::GetTypeName<App::CurveDataWrapper<Red::Vector2>>();
constexpr auto CurveDataWrapperVector3Name = Red::GetTypeName<App::CurveDataWrapper<Red::Vector3>>();
constexpr auto CurveDataWrapperVector4Name = Red::GetTypeName<App::CurveDataWrapper<Red::Vector4>>();
constexpr auto CurveDataWrapperHDRColorName = Red::GetTypeName<App::CurveDataWrapper<Red::HDRColor>>();
constexpr auto CurveDataPrefix = Red::GetTypePrefixStr<Red::CurveData>();

constexpr auto inkWidgetLibraryResourceTypeName = Red::CName("inkWidgetLibraryResource");
constexpr auto gameuiBaseUIDataTypeName = Red::CName("gameuiBaseUIData");
constexpr auto scnChatterTypeName = Red::CName("scnChatter");
constexpr auto audioEventElementTypeName = Red::CName("audioAudioEventMetadataArrayElement");
constexpr auto entLODDefinitionTypeName = Red::CName("entLODDefinition");
}

App::ScriptingService::ScriptingService(const std::filesystem::path& aStateDir)
{
    std::error_code error;
    if (!std::filesystem::exists(aStateDir, error))
    {
        if (!std::filesystem::create_directories(aStateDir, error))
        {
            LogError("Cannot create directory \"{}\" for persistent data: {}.", aStateDir.string(), error.message());
            return;
        }
    }

    ScriptableServiceContainer::SetStateDir(aStateDir);
}

void App::ScriptingService::OnBootstrap()
{
    HookAfter<Raw::ScriptBundle::Destruct>(&OnInitializeScripts).OrThrow();
    HookAfter<Raw::CGameFramework::InitializeGameInstance>(&OnInitializeGameInstance).OrThrow();
    HookBefore<Raw::ScriptValidator::Validate>(&OnValidateScripts).OrThrow();
    Hook<Raw::ScriptValidator::ValidateProperty>(&OnValidateProperty).OrThrow();
    HookAfter<Raw::ScriptOpCodes::Register>(&OnRegisterScriptOpCodes).OrThrow();
    HookAfter<Raw::CClass::CreateInstance>(&OnCreateInstance).OrThrow();
    Hook<Raw::GetScriptGameInstance>(&GetScriptGameInstance).OrThrow();
}

void App::ScriptingService::OnInitializeScripts(Red::ScriptBundle* aBundle)
{
    if (aBundle->baseBundle)
    {
        return;
    }

    Red::ResetResolvedFunctionCache();

    if (Red::CRTTISystem::Get()->GetFunction("InitializeScripts;"))
    {
        ScriptableServiceContainer::Get()->OnInitializeScripts();
    }
}

void App::ScriptingService::OnInitializeGameInstance()
{
    ScriptableServiceContainer::Get()->OnInitializeGameInstance();
}

void App::ScriptingService::OnValidateScripts(void* aValidator, Red::ScriptBundle* aBundle, void* aReport)
{
    if (aBundle->baseBundle)
    {
        return;
    }

    static const auto s_vanillaClasses = []() {
        Core::Set<Red::CName> vanillaClasses;

        {
            Red::DynArray<Red::CClass*> allClasses;
            Red::CRTTISystem::Get()->GetClasses(nullptr, allClasses);

            vanillaClasses.reserve(allClasses.size());

            for (auto& cls : allClasses)
            {
                if (cls->flags.isNative)
                {
                    vanillaClasses.insert(cls->name);
                }
            }
        }

        {
            Red::ScriptBundle vanillaBundle;
            if (vanillaBundle.Read(Env::GameScriptsBlobPath().string()))
            {
                for (auto& cls : vanillaBundle.classes)
                {
                    if (!cls->flags.isNative)
                    {
                        vanillaClasses.insert(cls->name);
                    }
                }
            }
        }

        return vanillaClasses;
    }();

    Red::GetClass<gameuiBaseUIDataTypeName>()->parent = Red::GetClass<ISerializableTypeName>();
    Red::GetClass<scnChatterTypeName>()->parent = Red::GetClass<ISerializableTypeName>();

    Red::ScriptClass* pISerializableClassDef{nullptr};
    Red::ScriptClass* pIScriptableClassDef{nullptr};

    for (auto& classDef : aBundle->classes)
    {
        if (classDef->flags.isNative)
        {
            if (classDef->name == ISerializableTypeName)
            {
                classDef->flags.isStruct = true;
                classDef->parent = nullptr;
                pISerializableClassDef = classDef;
            }
            else if (classDef->name == IScriptableTypeName)
            {
                pIScriptableClassDef = classDef;
            }
            else if (classDef->name == audioEventElementTypeName || classDef->name == entLODDefinitionTypeName)
            {
                classDef->flags.isStruct = true;
                classDef->parent = pISerializableClassDef;
            }
            else if (!classDef->flags.isStruct)
            {
                auto parentDef = classDef->parent;
                while (parentDef)
                {
                    if (parentDef->name == IScriptableTypeName)
                    {
                        break;
                    }
                    if (parentDef->name == ISerializableTypeName)
                    {
                        classDef->flags.isStruct = true;
                        break;
                    }
                    parentDef = parentDef->parent;
                }
            }

            if (auto nativeClass = Red::GetScriptClass(classDef->name))
            {
                classDef->flags.isAbstract = nativeClass->flags.isAbstract;

                if (classDef->flags.isStruct && !classDef->parent && nativeClass->parent &&
                    classDef->name != inkWidgetLibraryResourceTypeName)
                {
                    auto nativeParent = nativeClass->parent;
                    auto parentDef = aBundle->definitionsByName.Get(nativeParent->name);

                    if (!parentDef)
                    {
                        if (auto parentAlias = Red::GetScriptAlias(nativeParent->name))
                        {
                            parentDef = aBundle->definitionsByName.Get(parentAlias);
                        }
                    }

                    classDef->parent = reinterpret_cast<Red::ScriptClass*>(*parentDef);
                }
            }
        }
        else
        {
            if (!classDef->flags.isNative && !s_vanillaClasses.contains(classDef->name))
            {
                for (auto& prop : classDef->properties)
                {
                    prop->flags.isEditable = 1;
                }
            }

            if (!classDef->flags.isStruct)
            {
                auto parentDef = classDef->parent;
                while (parentDef)
                {
                    if (parentDef->name == IScriptableTypeName)
                    {
                        break;
                    }
                    if (parentDef->name == ISerializableTypeName)
                    {
                        classDef->parent = pIScriptableClassDef;
                        break;
                    }
                    parentDef = parentDef->parent;
                }
            }
        }
    }
}

bool App::ScriptingService::OnValidateProperty(void* aValidator, Red::ScriptProperty* aScriptProp,
                                               Red::CProperty* aNativeProp)
{
    auto* scriptType = aScriptProp->type;
    auto* nativeType = aNativeProp->type;

    if (scriptType->metaType == Red::EScriptType::Primitive ||
        scriptType->metaType == Red::EScriptType::Class ||
        scriptType->metaType == Red::EScriptType::DynArray ||
        scriptType->metaType == Red::EScriptType::StaticArray)
    {
        return OnValidateScriptType(nativeType, scriptType);
    }

    return Raw::ScriptValidator::ValidateProperty(aValidator, aScriptProp, aNativeProp);
}

bool App::ScriptingService::OnValidateScriptType(Red::IType* aNativeType, Red::ScriptType* aScriptType)
{
    if (aScriptType->metaType == Red::EScriptType::Primitive)
    {
        if (aNativeType->GetType() == Red::ERTTIType::BitField)
        {
            return true;
        }

        return OnValidateTypeName(aScriptType->name, aNativeType->GetName());
    }

    if (aScriptType->metaType == Red::EScriptType::Class)
    {
        return OnValidateTypeName(aScriptType->innerType->name, aNativeType->GetName());
    }

    if (aScriptType->metaType == Red::EScriptType::DynArray)
    {
        if (aNativeType->GetType() == Red::ERTTIType::Array)
        {
            auto nativeInnerType = reinterpret_cast<Red::CRTTIBaseArrayType*>(aNativeType)->innerType;
            auto scriptInnerType = reinterpret_cast<Red::ScriptType*>(aScriptType->innerType);

            return OnValidateScriptType(nativeInnerType, scriptInnerType);
        }
        return false;
    }

    if (aScriptType->metaType == Red::EScriptType::StaticArray)
    {
        if (aNativeType->GetType() == Red::ERTTIType::StaticArray ||
            aNativeType->GetType() == Red::ERTTIType::NativeArray ||
            aNativeType->GetType() == Red::ERTTIType::FixedArray)
        {
            auto nativeInnerType = reinterpret_cast<Red::CRTTIBaseArrayType*>(aNativeType)->innerType;
            auto scriptInnerType = reinterpret_cast<Red::ScriptType*>(aScriptType->innerType);

            return OnValidateScriptType(nativeInnerType, scriptInnerType);
        }
        return false;
    }

    return Raw::ScriptValidator::CompareType(aNativeType, aScriptType);
}

bool App::ScriptingService::OnValidateTypeName(Red::CName aScriptTypeName, Red::CName aNativeTypeName)
{
    if (aScriptTypeName == aNativeTypeName)
    {
        return true;
    }

    if (Red::CRTTISystem::Get()->ConvertScriptToNativeName(aScriptTypeName) == aNativeTypeName)
    {
        return true;
    }

    if (aScriptTypeName == ResourceWrapperName)
    {
        return strncmp(ResourceReferencePrefix.data(), aNativeTypeName.ToString(),
                       ResourceReferencePrefix.size() - 1) == 0;
    }

    if (aScriptTypeName == ResourceAsyncWrapperName || aScriptTypeName == ResourceScriptReferenceAlias)
    {
        return strncmp(ResourceAsyncReferencePrefix.data(), aNativeTypeName.ToString(),
                       ResourceAsyncReferencePrefix.size() - 1) == 0;
    }

    if (aScriptTypeName == CurveDataWrapperFloatName || aScriptTypeName == CurveDataWrapperVector2Name ||
        aScriptTypeName == CurveDataWrapperVector3Name || aScriptTypeName == CurveDataWrapperVector4Name ||
        aScriptTypeName == CurveDataWrapperHDRColorName)
    {
        return strncmp(CurveDataPrefix.data(), aNativeTypeName.ToString(), CurveDataPrefix.size() - 1) == 0;
    }

    return false;
}

void App::ScriptingService::OnRegisterScriptOpCodes()
{
    Raw::ScriptOpCodes::Handlers[Raw::ScriptOpCodes::New] = &ScriptOpCodeNew;
    Raw::ScriptOpCodes::Handlers[Raw::ScriptOpCodes::Cast] = &ScriptOpCodeCast;
}

void App::ScriptingService::ScriptOpCodeNew(Red::IScriptable*, Red::CStackFrame* aFrame, void* aRet,
                                            Red::IType*)
{
    auto instanceType = *reinterpret_cast<Red::CClass**>(aFrame->code);
    aFrame->code += sizeof(Red::CClass*);

    if (aRet)
    {
        *reinterpret_cast<Red::Handle<Red::ISerializable>*>(aRet) = Red::MakeScriptedHandle(instanceType);
    }
}

void App::ScriptingService::ScriptOpCodeCast(Red::IScriptable*, Red::CStackFrame* aFrame, void* aLhs,
                                             Red::IType*)
{
    auto lhsType = *reinterpret_cast<Red::CClass**>(aFrame->code);
    aFrame->code += sizeof(Red::CClass*);

    auto isWeak = *reinterpret_cast<bool*>(aFrame->code);
    aFrame->code += sizeof(bool);

    if (isWeak)
    {
        Red::WeakHandle<Red::ISerializable> rhsWeak;
        Red::GetParameter(aFrame, &rhsWeak);

        if (aLhs)
        {
            auto rhs = rhsWeak.Lock();
            if (rhs && !rhs->GetType()->IsA(lhsType))
            {
                rhs.Reset();
            }

            *reinterpret_cast<Red::WeakHandle<Red::ISerializable>*>(aLhs) = rhs;
        }
    }
    else
    {
        Red::Handle<Red::ISerializable> rhs;
        Red::GetParameter(aFrame, &rhs);

        if (aLhs)
        {
            if (rhs && !rhs->GetType()->IsA(lhsType))
            {
                rhs.Reset();
            }

            *reinterpret_cast<Red::Handle<Red::ISerializable>*>(aLhs) = rhs;
        }
    }
}

void App::ScriptingService::OnCreateInstance(void*& aInstance, Red::CClass* aClass, uint32_t, bool)
{
    if (aInstance && aClass->flags.isScriptedClass)
    {
        Red::CallVirtual(reinterpret_cast<Red::IScriptable*>(aInstance), aClass, "OnConstruct");
    }
}

void App::ScriptingService::GetScriptGameInstance(Red::IScriptable*, Red::CStackFrame* aFrame,
                                                  Red::ScriptGameInstance* aRet, Red::IType*)
{
    ++aFrame->code;

    if (aRet)
    {
        *aRet = Red::ScriptGameInstance{};
    }
}
