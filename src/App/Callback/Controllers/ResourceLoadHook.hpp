#pragma once

#include "App/Callback/CallbackSystem.hpp"
#include "App/Callback/CallbackSystemController.hpp"
#include "App/Callback/Events/ResourceEvent.hpp"
#include "App/Resource/SoundBanksJson.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Red/AudioSystem.hpp"
#include "Red/Shared/Serialization.hpp"

namespace App
{
class ResourceLoadHook
    : public CallbackSystemController
    , public Core::HookingAgent
{
public:
    constexpr static auto EventName = Red::CName("Resource/Load");
    constexpr static auto DeprecatedEventName = Red::CName("Resource/Loaded");

    Core::Map<Red::CName, Red::CName> GetEvents() override
    {
        return {{EventName, Red::GetTypeName<ResourceEvent>()}};
    }

    Core::Map<Red::CName, Red::CName> GetMappings() override
    {
        return {{DeprecatedEventName, EventName}};
    }

protected:
    bool OnActivateHook() override
    {
        return (IsHooked<Raw::RuntimeTables::LoadExports>() ||
                HookAfter<Raw::RuntimeTables::LoadExports>(&OnLoadExports)) &&
               (IsHooked<Raw::SoundBankManager::ReadSoundBanksJson>() ||
                HookAfter<Raw::SoundBankManager::ReadSoundBanksJson>(&OnReadSoundBanksJson));
    }

    bool OnDeactivateHook() override
    {
        return (!IsHooked<Raw::RuntimeTables::LoadExports>() ||
                Unhook<Raw::RuntimeTables::LoadExports>()) &&
               (!IsHooked<Raw::SoundBankManager::ReadSoundBanksJson>() ||
                Unhook<Raw::SoundBankManager::ReadSoundBanksJson>());
    }

    static void OnLoadExports(Red::RuntimeTables* aRuntimeTables, uint64_t a2, Red::IFile& aFile, Red::JobHandle& aJob,
                              Red::LoadingContext& aContext, Red::FileTables& aFileTables, Red::LoadingResult& aResult,
                              Red::AsyncSourceReadBuffer& aReadBuffer)
    {
        Red::JobQueue jobQueue;
        jobQueue.Wait(aJob);
        jobQueue.Dispatch([aResult](const Red::JobGroup& aJobGroup) {
            if (!aResult.roots.IsEmpty())
            {
                for (const auto& serializable : aResult.roots)
                {
                    if (const auto& resource = Red::Cast<Red::CResource>(serializable))
                    {
                        CallbackSystem::Get()->DispatchNativeEvent<ResourceEvent>(EventName, resource, aJobGroup);
                    }
                }
            }
        });

        aJob = jobQueue.Capture();
    }

    static void OnReadSoundBanksJson(void* aManager)
    {
        auto& registeredBanks = Red::SoundBankManager::RegisteredBanks::Ref(aManager);

        auto resource = Red::MakeHandle<SoundBanksJson>();
        resource->path = R"(base\sound\event\soundbanks.json)";
        resource->soundBanks.Reserve(registeredBanks.size);

        registeredBanks.ForEach([&resource](const Red::CName& aName, Red::SharedPtr<Red::SoundBankEntry>& aEntry) {
            resource->soundBanks.EmplaceBack(*aEntry);
        });

        if (CallbackSystem::Get()->DispatchNativeEvent<ResourceEvent>(EventName, resource))
        {
            for (auto& resourceEntry : resource->soundBanks)
            {
                if (auto existingEntry = registeredBanks.Get(resourceEntry.name))
                {
                    **existingEntry = resourceEntry;
                }
                else
                {
                    registeredBanks.Insert(resourceEntry.name, Red::MakeShared<Red::SoundBankEntry>(resourceEntry));
                }
            }
        }
    }
};
}
