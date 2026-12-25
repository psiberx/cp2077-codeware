#pragma once

#include "App/Resource/PackageBuffer.hpp"
#include "Red/Shared/PackageBuilder.hpp"

namespace App
{
struct EntityPackageBuilder : Red::IScriptable
{
    EntityPackageBuilder()
    {
        packageBuilder.Initialize({.useArrayDiffSerializer = true});
    }

    void AddPackage(const Red::Handle<PackageBufferWrapper>& aBuffer)
    {
        append = aBuffer;
    }

    void AddEntity(const Red::Handle<Red::Entity>& aEntity)
    {
        entity = aEntity;
    }

    void AddComponent(const Red::Handle<Red::IComponent>& aComponent)
    {
        components.PushBack(aComponent);
    }

    void AddComponents(const Red::DynArray<Red::Handle<Red::IComponent>>& aComponents)
    {
        components.Insert(components.End(), aComponents.Begin(), aComponents.End());
    }

    void Save(const Red::Handle<PackageBufferWrapper>& aBuffer)
    {
        if (!aBuffer)
        {
            return;
        }

        int16_t entityIndex = -1;
        Red::DynArray<Red::CRUID> cruids;

        if (append && append->entityLayout)
        {
            packageBuilder.AppendPackage(append->entityLayout->package);

            entityIndex = append->entityLayout->entityIndex;
            cruids.Assign(append->entityLayout->cruids);
        }

        if (entity)
        {
            if (entityIndex < 0)
            {
                entityIndex = static_cast<int16_t>(packageBuilder.WriteObject(entity));
                cruids.EmplaceBack();
            }
            else
            {
                packageBuilder.OverrideObject(entityIndex, entity);
            }
        }

        for (const auto& component : components)
        {
            packageBuilder.WriteObject(component);
            cruids.PushBack(component->id);
        }

        Red::EntityLayoutSaver layoutSaver{entityIndex, {cruids.Data(), cruids.Size()}};
        auto packageData = packageBuilder.BuildPackage(layoutSaver);

        aBuffer->UpdateData(std::move(packageData));
    }

    Red::PackageBuilder packageBuilder;
    Red::Handle<Red::Entity> entity;
    Red::DynArray<Red::Handle<Red::IComponent>> components;
    Red::Handle<PackageBufferWrapper> append;

    RTTI_IMPL_TYPEINFO(EntityPackageBuilder);
    RTTI_IMPL_ALLOCATOR();
};
}

RTTI_DEFINE_CLASS(App::EntityPackageBuilder, {
    RTTI_METHOD(AddPackage);
    RTTI_METHOD(AddEntity);
    RTTI_METHOD(AddComponent);
    RTTI_METHOD(AddComponents);
    RTTI_METHOD(Save);
});
