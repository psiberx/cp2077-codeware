#pragma once

#include "Red/Shared/Serialization.hpp"

namespace Red
{
struct Image
{
    using AllocatorType = Memory::EngineAllocator;

    ~Image();

    void* pixels;    // 00
    uint32_t unk08;  // 08
    uint32_t unk0C;  // 0C
    uint32_t unk10;  // 10
    uint32_t unk14;  // 14
    uint8_t unk18;   // 18
    uint8_t unk19;   // 19
    uint16_t unk1A;  // 1A
    uint16_t width;  // 1C
    uint16_t height; // 1E
    uint16_t unk20;  // 20
    float unk24;     // 24
    void* userData;  // 28
};
RED4EXT_ASSERT_SIZE(Image, 0x30);

struct BaseImageLoader
{
    virtual ~BaseImageLoader() = 0; // 00
    virtual void sub_08() = 0;      // 08

    static SharedPtr<Image> Load(IFile* aFile, const char* aExtension);
};
RED4EXT_ASSERT_SIZE(BaseImageLoader, 0x8);

struct ImageTextureGenerator : IDynamicTextureGenerator
{
    static constexpr const char* NAME = "ImageTextureGenerator";
    static constexpr const char* ALIAS = NAME;

    IRenderResource* resource;  // 38
    SpinLock lock;              // 40
    uint8_t unk44[0x48 - 0x44]; // 44
    SharedPtr<Image> image;     // 48
    uint32_t width;             // 58
    uint32_t height;            // 5C
};
RED4EXT_ASSERT_SIZE(ImageTextureGenerator, 0x60);
RED4EXT_ASSERT_OFFSET(ImageTextureGenerator, image, 0x48);
}

namespace Raw::BaseImageLoader
{
constexpr auto Load = Core::RawFunc<
    /* addr = */ Red::AddressLib::BaseImageLoader_Load,
    /* type = */ void* (*)(Red::SharedPtr<Red::Image>& aOut, Red::IFile* aFile, const char* aExtension)>();
}

namespace Raw::DynamicTexture
{
using Setup = Core::OffsetPtr<0x60, Red::STextureGroupSetup>;

constexpr auto RecreateRenderResource = Core::RawFunc<
    /* addr = */ Red::AddressLib::DynamicTexture_RecreateRenderResource,
    /* type = */ void (*)(Red::DynamicTexture* aTexture)>();
}

namespace Red
{
inline Image::~Image()
{
    if (pixels)
    {
        auto allocator = Memory::ImageAllocator::Get();
        allocator->Free(pixels);

        pixels = nullptr;
    }
}

inline SharedPtr<Image> BaseImageLoader::Load(IFile* aFile, const char* aExtension)
{
    SharedPtr<Image> image;
    Raw::BaseImageLoader::Load(image, aFile, aExtension);
    return image;
}

inline Handle<DynamicTexture> CreateDynamicTextureFromPNG(const CString& aPath)
{
    auto reader = RawFileReader::Create(aPath);

    if (!reader)
    {
        return {};
    }

    auto image = BaseImageLoader::Load(reader, "png");

    if (!image)
    {
        return {};
    }

    auto generator = MakeScriptedHandle<ImageTextureGenerator>();
    generator->image = std::move(image);

    auto texture = MakeScriptedHandle<DynamicTexture>();
    texture->width = generator->image->width;
    texture->height = generator->image->height;
    texture->samplesCount = 1;
    texture->dataFormat = DynamicTextureDataFormat::RGBA_Uint8_SRGB;
    texture->generator = generator;

    auto* setup = Raw::DynamicTexture::Setup::Ptr(texture);
    setup->group = GpuWrapApi::eTextureGroup::TEXG_Generic_UI;

    Raw::DynamicTexture::RecreateRenderResource(texture);

    return texture;
}
}
