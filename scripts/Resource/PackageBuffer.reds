public native class PackageBuffer {
    public native func IsValid() -> Bool
    public native func IsLoaded() -> Bool
    public native func IsDeferred() -> Bool
    public native func GetJobHandle() -> JobHandle
}
