public native class EntityPackageLoader {
    public native func Load(buffer: ref<PackageBuffer>, opt skipPostLoad: Bool, opt skipImports: Bool)
    public native func LoadAsync(buffer: ref<PackageBuffer>, opt skipPostLoad: Bool, opt skipImports: Bool)
    public native func IsValid() -> Bool
    public native func IsLoaded() -> Bool
    public native func GetJobHandle() -> JobHandle
    public native func GetObjects() -> array<ref<ISerializable>>
    public native func GetNumObjects() -> Int32
    public native func GetObject(index: Int32) -> ref<ISerializable>
    public native func GetEntity() -> ref<Entity>
    public native func GetComponents() -> array<ref<IComponent>>
}
