public native class EntityPackageBuilder {
    public native func AddPackage(buffer: ref<PackageBuffer>)
    public native func AddEntity(entity: ref<Entity>)
    public native func AddComponent(component: ref<IComponent>)
    public native func AddComponents(components: array<ref<IComponent>>)
    public native func Save(buffer: ref<PackageBuffer>)
}
