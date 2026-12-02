#pragma once

namespace Red
{
struct BlobView
{
    void* data;    // 00
    uint32_t size; // 08
};
RED4EXT_ASSERT_SIZE(BlobView, 0x10);

struct BlobSpan
{
    void* data;    // 00
    uint32_t size; // 08
};
RED4EXT_ASSERT_SIZE(BlobSpan, 0x10);
}