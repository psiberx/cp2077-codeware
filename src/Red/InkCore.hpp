#pragma once

#include "Red/Shared/Image.hpp"

namespace Red
{
struct EventManager {};
}

namespace Raw::inkLayer
{
constexpr auto RegisterListener = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLayer_RegisterListener,
    /* type = */ void (*)(Red::inkLayer* aLayer, const Red::Handle<Red::IScriptable>& aListener)>();

constexpr auto AttachWidgetTree = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLayer_AttachWidgetTree,
    /* type = */ uint64_t (*)(Red::inkLayer* aLayer,
                              const Red::Handle<Red::inkWidget>& aWidget,
                              const Red::WeakHandle<Red::inkLayerProxy>& aProxy)>();
}

namespace Raw::inkWidget
{
using EventManager = Core::OffsetPtr<0x50, Red::EventManager>;

constexpr auto GetLayer = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_GetLayer,
    /* type = */ void (*)(Red::inkWidget* aWidget, Red::Handle<Red::inkLayerProxy>& aProxy)>();

constexpr auto SetLayer = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_SetLayer,
    /* type = */ void (*)(Red::inkWidget* aWidget, Red::Handle<Red::inkLayerProxy>& aProxy)>();

constexpr auto ScriptReparent = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_ScriptReparent,
    /* type = */ void (*)(Red::inkWidget* aWidget, Red::CStackFrame* aFrame, void*, void*)>();

constexpr auto TriggerEvent = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_TriggerEvent,
    /* type = */ bool (*)(void* aManager, Red::CName aName, Red::Handle<Red::Event> aObject)>();
}

namespace Raw::inkCompoundWidget
{
constexpr auto ScriptAddChild = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_ScriptAddChild,
    /* type = */ void (*)(Red::inkCompoundWidget* aWidget, Red::CStackFrame* aFrame, void*, void*)>();
}

namespace Raw::inkImageWidget
{
constexpr auto SetDynamicAtlas = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkImageWidget_SetDynamicAtlas,
    /* type = */ void (*)(Red::inkImageWidget* aWidget, const Red::Handle<Red::inkTextureAtlas>& aAtlas)>();

constexpr auto SetDynamicTexture = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkImageWidget_SetDynamicTexture,
    /* type = */ void (*)(Red::inkImageWidget* aWidget, const Red::Handle<Red::DynamicTexture>& aTexture)>();
}

namespace Raw::inkTextureAtlas
{
constexpr auto CreateFromDynamicTexture = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkTextureAtlas_CreateFromDynamicTexture,
    /* type = */ void* (*)(Red::Handle<Red::inkTextureAtlas>& aOut,
                           const Red::Handle<Red::DynamicTexture>& aTexture)>();

constexpr auto AddPart = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkTextureAtlas_AddPart,
    /* type = */ void* (*)(Red::inkTextureAtlas* aAtlas, const Red::Vector2& aOffset, const Red::Vector2& aSize,
                           Red::CName aName)>();
}

namespace Raw::inkLogicController
{
constexpr auto OnInitialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLogicController_OnInitialize,
    /* type = */ void (*)(Red::inkLogicController* aController)>();

constexpr auto OnUninitialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLogicController_OnUninitialize,
    /* type = */ void (*)(Red::inkLogicController* aController)>();

constexpr auto OnArrangeChildrenComplete = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLogicController_OnArrangeChildrenComplete,
    /* type = */ void (*)(Red::inkLogicController* aController)>();
}

namespace Red
{
inline Handle<inkTextureAtlas> CreateDynamicAtlasFromPNG(const CString& aPath)
{
    auto texture = CreateDynamicTextureFromPNG(aPath);

    if (!texture)
    {
        return {};
    }

    Handle<inkTextureAtlas> atlas;
    Raw::inkTextureAtlas::CreateFromDynamicTexture(atlas, texture);

    Vector2 pos{};
    Vector2 size{static_cast<float>(texture->width), static_cast<float>(texture->height)};
    Raw::inkTextureAtlas::AddPart(atlas, pos, size, "img");

    return atlas;
}
}
