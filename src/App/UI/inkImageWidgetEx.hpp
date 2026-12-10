#pragma once

#include "Red/Shared/InkCore.hpp"

namespace App
{
struct inkImageWidgetEx : Red::inkImageWidget
{
    void SetDynamicTexture(const Red::Handle<Red::DynamicTexture>& aTexture)
    {
        Raw::inkImageWidget::SetDynamicTexture(this, aTexture);
    }

    void SetDynamicAtlas(const Red::Handle<Red::inkTextureAtlas>& aAtlas)
    {
        Raw::inkImageWidget::SetDynamicAtlas(this, aAtlas);
    }
};
}

RTTI_EXPAND_CLASS(Red::inkImageWidget, App::inkImageWidgetEx, {
    RTTI_METHOD(SetDynamicTexture);
    RTTI_METHOD(SetDynamicAtlas);
});
