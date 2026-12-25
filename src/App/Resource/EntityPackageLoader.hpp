#pragma once

#include "App/Resource/PackageBuffer.hpp"

namespace App
{
struct EntityPackageLoader : Red::IScriptable
{
    EntityPackageLoader() = default;

    void Load(const Red::Handle<PackageBufferWrapper>& aTarget, Red::Optional<bool> aSkipPostLoad,
              Red::Optional<bool> aSkipImports)
    {
        if (target)
        {
            return;
        }

        target = aTarget;

        if (!target->IsLoaded())
        {
            Red::WaitForJob(target->GetJobHandle(), std::chrono::milliseconds(5000));
        }

        layoutLoader = Core::MakeUnique<Red::EntityLayoutLoader>(*target->dataBuffer);
        layoutLoader->Load();

        objectLoader = Core::MakeUnique<Red::PackageObjectLoader>(layoutLoader->layout);
        objectLoader->disablePostLoad = aSkipPostLoad;
        objectLoader->disableImports = aSkipImports;
        objectLoader->LoadSync();

        loaded.store(true, std::memory_order_relaxed);
    }

    void LoadAsync(const Red::Handle<PackageBufferWrapper>& aTarget, Red::Optional<bool> aSkipPostLoad,
                   Red::Optional<bool> aSkipImports)
    {
        if (target)
        {
            return;
        }

        target = aTarget;

        Red::JobQueue jobQueue;
        jobQueue.Wait(target->GetJobHandle());
        jobQueue.Dispatch([self = Red::ToHandle(this), aSkipPostLoad, aSkipImports](const Red::JobGroup& aJobGroup) {
            self->layoutLoader = Core::MakeUnique<Red::EntityLayoutLoader>(*self->target->dataBuffer);
            self->layoutLoader->Load();

            self->objectLoader = Core::MakeUnique<Red::PackageObjectLoader>(self->layoutLoader->layout);
            self->objectLoader->disablePostLoad = aSkipPostLoad;
            self->objectLoader->disableImports = aSkipImports;
            self->loadingJob = self->objectLoader->LoadAsync();

            Red::JobQueue jobQueue(aJobGroup);
            jobQueue.Dispatch([self]() {
                self->loaded.store(true, std::memory_order_relaxed);
            });
        });

        loadingJob = jobQueue.Capture();
    }

    void RegisterCallback(const Red::Handle<Red::IScriptable>& aContext, Red::CName aCallback)
    {
        if (!objectLoader)
        {
            return;
        }

        Red::JobQueue jobQueue;
        jobQueue.Wait(loadingJob);
        jobQueue.Dispatch([self = Red::ToHandle(this), contextWeak = Red::ToWeakHandle(aContext), aCallback]() {
            if (contextWeak.instance)
            {
                if (const auto listener = contextWeak.Lock())
                {
                    Red::CallVirtual(listener, aCallback, self);
                }
            }
            else
            {
                Red::CallGlobal(aCallback, self);
            }
        });
    }

    bool IsValid() const
    {
        return target && target->IsValid();
    }

    bool IsLoaded() const
    {
        return loaded.load(std::memory_order_relaxed);
    }

    JobHandle GetJobHandle() const
    {
        return loadingJob;
    }

    Red::DynArray<Red::Handle<Red::ISerializable>> GetObjects() const
    {
        if (!IsLoaded())
        {
            return {};
        }

        return objectLoader->results;
    }

    int32_t GetNumObjects() const
    {
        if (!IsLoaded())
        {
            return 0;
        }

        return static_cast<int32_t>(objectLoader->results.Size());
    }

    Red::Handle<Red::ISerializable> GetObject(int32_t aIndex) const
    {
        if (!IsLoaded() || aIndex < 0 || aIndex >= objectLoader->results.Size())
        {
            return {};
        }

        return objectLoader->results[aIndex];
    }

    Red::Handle<Red::Entity> GetEntity() const
    {
        if (!IsLoaded() || layoutLoader->layout.entityIndex < 0)
        {
            return {};
        }

        return Red::Cast<Red::Entity>(objectLoader->results[layoutLoader->layout.entityIndex]);
    }

    Red::DynArray<Red::Handle<Red::IComponent>> GetComponents() const
    {
        if (!IsLoaded())
        {
            return {};
        }

        Red::DynArray<Red::Handle<Red::IComponent>> components;
        components.Assign(*reinterpret_cast<Red::DynArray<Red::Handle<Red::IComponent>>*>(&objectLoader->results));

        if (layoutLoader->layout.entityIndex >= 0)
        {
            components.RemoveAt(layoutLoader->layout.entityIndex);
        }

        return components;
    }

    Red::Handle<PackageBufferWrapper> target;
    Core::UniquePtr<Red::EntityLayoutLoader> layoutLoader;
    Core::UniquePtr<Red::PackageObjectLoader> objectLoader;
    Red::JobHandle loadingJob;
    std::atomic<bool> loaded;

    RTTI_IMPL_TYPEINFO(EntityPackageLoader);
    RTTI_IMPL_ALLOCATOR();
};
}

RTTI_DEFINE_CLASS(App::EntityPackageLoader, {
    RTTI_METHOD(Load);
    RTTI_METHOD(LoadAsync);
    RTTI_METHOD(IsValid);
    RTTI_METHOD(IsLoaded);
    RTTI_METHOD(GetJobHandle);
    RTTI_METHOD(GetObjects);
    RTTI_METHOD(GetNumObjects);
    RTTI_METHOD(GetObject);
    RTTI_METHOD(GetEntity);
    RTTI_METHOD(GetComponents);
});
