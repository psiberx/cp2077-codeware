#pragma once

#include "App/Shared/ResourcePathRegistry.hpp"
#include "Core/Foundation/Feature.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Core/Logging/LoggingAgent.hpp"
#include "Red/Shared/ResourceDepot.hpp"

namespace App
{
class ResourceDepotService
    : public Core::Feature
    , public Core::HookingAgent
    , public Core::LoggingAgent
{
public:
    ResourceDepotService(const std::filesystem::path& aDepotDir);

    bool WriteFileResource(Red::ResourcePath aPath, const Red::Handle<Red::CResource>& aResource);
    Red::Handle<Red::CResource> ReadFileResource(Red::ResourcePath aPath);
    bool RemoveFileResource(Red::ResourcePath aPath);
    void RefreshFileCache();

protected:
    void OnBootstrap() override;

    static void* OnResourceRequest(Red::ResourceDepot* aDepot, Red::IAsyncSourcePtr& aOut, Red::ResourcePath aPath,
                                   Red::RawDiskPosition& aArchive);
    static bool OnResourceCheck(Red::ResourceDepot* aDepot, Red::ResourcePath aPath);

    static void PrepareDepotDir();
    static void ScanDepotDir();
    static std::filesystem::path FindFileResource(Red::ResourcePath aPath);
    static bool FileResourceExists(Red::ResourcePath aPath);

    static inline std::filesystem::path s_depotDir;
    static inline bool s_depotDirReady;
    static inline Red::SharedSpinLock s_depotFileLock;
    static inline Core::Map<Red::ResourcePath, std::filesystem::path> s_depotFileMap;
    static inline Core::SharedPtr<ResourcePathRegistry> s_pathRegistry;
};
}
