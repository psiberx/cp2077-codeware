public native class ResourceDepot {
    public native func ArchiveExists(name: String) -> Bool
    public native func ResourceExists(path: ResRef) -> Bool
    public native func LoadResource(path: ResRef) -> ref<ResourceToken>
    public native func RemoveResourceFromCache(path: ResRef)
    public native func WriteFileResource(path: ResRef, resource: ref<CResource>) -> Bool
    public native func ReadFileResource(path: ResRef) -> ref<CResource>
    public native func RemoveFileResource(path: ResRef) -> Bool
    public native func RefreshFileCache()
}

@addMethod(GameInstance)
public static native func GetResourceDepot() -> ref<ResourceDepot>
