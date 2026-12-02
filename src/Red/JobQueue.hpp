#pragma once

namespace Red
{
struct JobCompletionDeferral
{
    const char* unk00; // 00
    void* unk08;       // 08
    JobHandle handle;  // 10
    uint32_t finished; // 18
    uint32_t unk1C;    // 1C
};
RED4EXT_ASSERT_SIZE(JobCompletionDeferral, 0x20);
RED4EXT_ASSERT_OFFSET(JobCompletionDeferral, handle, 0x10);
RED4EXT_ASSERT_OFFSET(JobCompletionDeferral, finished, 0x18);
}

namespace Raw::JobHandle
{
constexpr auto Wait = Core::RawFunc<
    /* addr = */ Red::AddressLib::JobHandle_Wait,
    /* type = */ bool (*)(Red::JobHandle& aJob)>();
}
