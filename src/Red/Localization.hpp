#pragma once

namespace Red
{
struct OnScreensRepositoryAsyncContext
{
    void* repository;
    DynArray<ResourceTokenPtr<JsonResource>> tokens;
};
}

namespace Raw::Localization
{
constexpr auto LoadTexts = Core::RawFunc<
    /* addr = */ Red::AddressLib::Localization_LoadOnScreens,
    /* type = */ uint64_t (*)(Red::Handle<Red::localizationPersistenceOnScreenEntries>& aOut,
                              Red::ResourcePath aPath)>();

constexpr auto LoadTextsAsync = Core::RawFunc<
    /* addr = */ Red::AddressLib::Localization_LoadOnScreensAsync,
    /* type = */ void (*)(Red::OnScreensRepositoryAsyncContext* aContext)>();
}
