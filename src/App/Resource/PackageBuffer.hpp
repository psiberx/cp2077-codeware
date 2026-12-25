#pragma once

#include "Red/Shared/PackageBuilder.hpp"

namespace App
{
struct PackageBufferWrapper : Red::IScriptable
{
    PackageBufferWrapper() = default;

    PackageBufferWrapper(Red::Handle<ISerializable> aOwner, Red::DataBuffer& aDataBuffer)
        : owner(std::move(aOwner))
    {
        LoadFromDataBuffer(aDataBuffer);
    }

    PackageBufferWrapper(Red::Handle<ISerializable> aOwner, Red::DataBuffer& aDataBuffer,
                         Red::EntityLayout& aEntityLayout)
        : owner(std::move(aOwner))
        , entityLayout(&aEntityLayout)
    {
        LoadFromDataBuffer(aDataBuffer);
    }

    PackageBufferWrapper(Red::Handle<ISerializable> aOwner, Red::DeferredDataBuffer& aDataBuffer)
        : owner(std::move(aOwner))
    {
        LoadFromDeferredBuffer(aDataBuffer);
    }

    PackageBufferWrapper(Red::Handle<ISerializable> aOwner, Red::DeferredDataBuffer& aDataBuffer,
                         Red::EntityLayout& aEntityLayout)
        : owner(std::move(aOwner))
        , entityLayout(&aEntityLayout)
    {
        LoadFromDeferredBuffer(aDataBuffer);
    }

    void LoadFromDataBuffer(Red::DataBuffer& aDataBuffer)
    {
        dataBuffer = &aDataBuffer.buffer;
        UpdateLayout();
    }

    void LoadFromDeferredBuffer(Red::DeferredDataBuffer& aDataBuffer)
    {
        deferredBuffer = &aDataBuffer;

        {
            std::shared_lock _(aDataBuffer.lock);

            if (deferredBuffer->state == Red::DeferredDataBufferState::Loaded)
            {
                dataBuffer = deferredBuffer->raw;
                return;
            }
        }

        auto deferredToken = deferredBuffer->LoadAsync();

        Red::JobQueue jobQueue;
        jobQueue.Wait(deferredToken->job);
        jobQueue.Dispatch([selfWeak = Red::ToWeakHandle(this)]() {
            if (const auto self = selfWeak.Lock())
            {
                self->dataBuffer = self->deferredBuffer->raw;
                self->UpdateLayout();
            }
        });
        
        loadingJob = jobQueue.Capture();
    }

    bool IsValid() const
    {
        return dataBuffer || deferredBuffer;
    }

    bool IsDeferred() const
    {
        return deferredBuffer;
    }

    bool IsLoaded() const
    {
        return dataBuffer;
    }

    JobHandle GetJobHandle() const
    {
        return loadingJob;
    }

    void UpdateData(Red::CompiledPackage&& aPackage)
    {
        if (deferredBuffer)
        {
            std::shared_lock _(deferredBuffer->lock);

            deferredBuffer->raw = Red::MakeShared<Red::RawBuffer>(std::move(aPackage.buffer));
            deferredBuffer->state = Red::DeferredDataBufferState::Loaded;

            dataBuffer = deferredBuffer->raw;
        }
        else if (dataBuffer)
        {
            *dataBuffer = std::move(aPackage.buffer);
        }

        UpdateLayout();
    }

    void UpdateLayout() const
    {
        if (dataBuffer && entityLayout)
        {
            Red::EntityLayoutLoader layoutLoader{*dataBuffer};
            layoutLoader.Load(*entityLayout);
        }
    }

    Red::Handle<ISerializable> owner;
    Red::EntityLayout* entityLayout{};
    Red::RawBuffer* dataBuffer{};
    Red::DeferredDataBuffer* deferredBuffer{};
    Red::JobHandle loadingJob;

    RTTI_IMPL_TYPEINFO(PackageBufferWrapper);
    RTTI_IMPL_ALLOCATOR();
};
}

RTTI_DEFINE_CLASS(App::PackageBufferWrapper, "PackageBuffer", {
    RTTI_METHOD(IsValid);
    RTTI_METHOD(IsDeferred);
    RTTI_METHOD(IsLoaded);
    RTTI_METHOD(GetJobHandle);
});
