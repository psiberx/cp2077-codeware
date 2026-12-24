#pragma once

#include "Red/Shared/PhotoMode.hpp"

namespace App
{
struct PhotoModeSystemEx : Red::gamePhotoModeSystem
{
    Red::Handle<Red::gamePuppet> GetPlayerPuppet()
    {
        if (auto* player = Raw::PhotoModeSystem::Player::Ref(this))
        {
            return player->puppet;
        }

        return {};
    }

    Red::Handle<Red::gamePuppet> GetCharacterPuppet(int32_t aIndex)
    {
        if (aIndex < 0 || aIndex >= 3)
        {
            return {};
        }

        if (auto* character = Raw::PhotoModeSystem::SpawnList::Ref(this)[aIndex])
        {
            return character->puppet;
        }

        return {};
    }

    void RefreshTweakDBSettings()
    {
        Raw::PhotoModeSystem::BackgroundViewNodeRef::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraAspectRatioLabels::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraDefaultFov::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraDefaultRoll::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraFppPitchMax::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraFppPitchMin::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraFppYawMax::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraFppYawMin::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraMaxDistance::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraMaxFov::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraMaxRoll::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraMinFov::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraMinRoll::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CameraPresetLabels::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterCollisionHeightList::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterCollisionRadiusList::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterCustomizableList::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterEnabledList::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterExpressionChangingList::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterForceLod0Distance::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterHideDistance::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterLocalizedNameList::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterMaxHeightAdjust::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterMaxPositionAdjust::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterMaxRotationAdjust::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterQuestFactList::Ref(this).Invalidate();
        Raw::PhotoModeSystem::CharacterRecordList::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DisplayNumbersInUI::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofApertureDefault::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofApertureMax::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofApertureMin::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofApertureScalingDistanceEnd::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofApertureScalingDistanceStart::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofApertureStep::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofFocusDistanceDefault::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofFocusDistanceMax::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofFocusDistanceMin::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofFocusDistanceStep::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DofFocusRangeScaling::Ref(this).Invalidate();
        Raw::PhotoModeSystem::DroneCameraPuppetNames::Ref(this).Invalidate();
        Raw::PhotoModeSystem::ExtraCollisionRadius::Ref(this).Invalidate();
        Raw::PhotoModeSystem::InitializationAnimationTimeMin::Ref(this).Invalidate();
        Raw::PhotoModeSystem::NpcCollisionHeight::Ref(this).Invalidate();
        Raw::PhotoModeSystem::NpcCollisionRadius::Ref(this).Invalidate();
        Raw::PhotoModeSystem::PostFXBrightnessRange::Ref(this).Invalidate();
        Raw::PhotoModeSystem::PostFXChromaticAberrationRange::Ref(this).Invalidate();
        Raw::PhotoModeSystem::PostFXContrastPivot::Ref(this).Invalidate();
        Raw::PhotoModeSystem::PostFXContrastRange::Ref(this).Invalidate();
        Raw::PhotoModeSystem::PostFXGrainMax::Ref(this).Invalidate();
        Raw::PhotoModeSystem::PostFXHighlightsRange::Ref(this).Invalidate();
        Raw::PhotoModeSystem::PostFXVignetteExpMax::Ref(this).Invalidate();
        Raw::PhotoModeSystem::PostFXVignetteRadius::Ref(this).Invalidate();
        Raw::PhotoModeSystem::StickerSlotsCount::Ref(this).Invalidate();
        Raw::PhotoModeSystem::VehicleForceLod0Distance::Ref(this).Invalidate();
        Raw::PhotoModeSystem::WeatherOptionLocKeys::Ref(this).Invalidate();
    }
};
}

RTTI_EXPAND_CLASS(Red::gamePhotoModeSystem, App::PhotoModeSystemEx, {
    RTTI_METHOD(GetPlayerPuppet);
    RTTI_METHOD(GetCharacterPuppet);
    RTTI_METHOD(RefreshTweakDBSettings);
});
