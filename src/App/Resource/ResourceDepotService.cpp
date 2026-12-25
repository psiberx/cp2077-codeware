#include "ResourceDepotService.hpp"
#include "Red/Shared/Serialization.hpp"

App::ResourceDepotService::ResourceDepotService(const std::filesystem::path& aDepotDir)
{
    s_depotDir = aDepotDir;

    PrepareDepotDir();
    ScanDepotDir();
}

void App::ResourceDepotService::OnBootstrap()
{
    if (s_depotDirReady)
    {
        Hook<Raw::ResourceDepot::RequestResource>(&OnResourceRequest).OrThrow();
        Hook<Raw::ResourceDepot::CheckResource>(&OnResourceCheck).OrThrow();
    }

    s_pathRegistry = Resolve<ResourcePathRegistry>();
}

void* App::ResourceDepotService::OnResourceRequest(Red::ResourceDepot* aDepot, Red::IAsyncSourcePtr& aOut,
                                                   Red::ResourcePath aPath, Red::RawDiskPosition& aArchive)
{
    auto filePath = FindFileResource(aPath);

    if (!filePath.empty())
    {
        auto handle = Red::AsyncIO::Get()->OpenFile(filePath.string().data(), 0);
        if (handle != Red::InvalidFileHandle)
        {
            aOut.instance = nullptr;
            aOut.refCount = nullptr;

            aOut = Red::MakeShared<Red::ResourceAsyncSource>(handle, "");
            Red::AsyncIO::Get()->ReleaseFile(handle);

            return &aOut;
        }
    }

    return Raw::ResourceDepot::RequestResource(aDepot, aOut, aPath, aArchive);
}

bool App::ResourceDepotService::OnResourceCheck(Red::ResourceDepot* aDepot, Red::ResourcePath aPath)
{
    return Raw::ResourceDepot::CheckResource(aDepot, aPath) || FileResourceExists(aPath);
}

void App::ResourceDepotService::PrepareDepotDir()
{
    std::error_code error;

    if (!std::filesystem::exists(s_depotDir, error))
    {
        if (!std::filesystem::create_directories(s_depotDir, error))
        {
            LogWarning("Cannot create depot directory \"{}\": {}.", s_depotDir.string(), error.message());
            return;
        }
    }

    s_depotDirReady = true;
}

void App::ResourceDepotService::ScanDepotDir()
{
    if (!s_depotDirReady)
    {
        return;
    }

    std::unique_lock _(s_depotFileLock);

    s_depotFileMap.clear();

    for (const auto& entry : std::filesystem::recursive_directory_iterator(s_depotDir))
    {
        if (entry.is_regular_file())
        {
            const auto relativePath = std::filesystem::relative(entry.path(), s_depotDir);
            const auto resourcePath = Red::ResourcePath(relativePath.string().data());

            s_depotFileMap[resourcePath] = entry.path();
        }
    }
}

std::filesystem::path App::ResourceDepotService::FindFileResource(Red::ResourcePath aPath)
{
    std::shared_lock _(s_depotFileLock);
    const auto fileIt = s_depotFileMap.find(aPath);

    if (fileIt == s_depotFileMap.end())
    {
        return {};
    }

    return fileIt.value();
}

bool App::ResourceDepotService::FileResourceExists(Red::ResourcePath aPath)
{
    std::shared_lock _(s_depotFileLock);
    const auto fileIt = s_depotFileMap.find(aPath);

    return fileIt != s_depotFileMap.end();
}

bool App::ResourceDepotService::WriteFileResource(Red::ResourcePath aPath, const Red::Handle<Red::CResource>& aResource)
{
    auto filePath = FindFileResource(aPath);

    if (filePath.empty())
    {
        auto resourcePathStr = s_pathRegistry->ResolvePath(aPath);

        if (resourcePathStr.empty())
        {
            return false;
        }

        filePath = s_depotDir / resourcePathStr;
    }

    {
        std::error_code error;
        std::filesystem::create_directories(filePath.parent_path(), error);

        if (error)
        {
            return false;
        }
    }

    {
        std::unique_lock _(s_depotFileLock);

        auto written = Red::ResourceSerializer::WriteToFile(aResource, filePath);

        if (!written)
        {
            return false;
        }

        s_depotFileMap[aPath] = filePath;
        aResource->path = aPath;
    }

    return true;
}

Red::Handle<Red::CResource> App::ResourceDepotService::ReadFileResource(Red::ResourcePath aPath)
{
    auto filePath = FindFileResource(aPath);

    if (filePath.empty())
    {
        return {};
    }

    Red::Handle<Red::CResource> resource;
    Red::ResourceSerializer::ReadFromFile(resource, filePath);

    if (resource)
    {
        resource->path = aPath;
    }

    return resource;
}

bool App::ResourceDepotService::RemoveFileResource(Red::ResourcePath aPath)
{
    auto filePath = FindFileResource(aPath);

    if (filePath.empty())
    {
        return {};
    }

    {
        std::unique_lock _(s_depotFileLock);

        std::error_code error;
        if (std::filesystem::exists(filePath, error))
        {
            if (!std::filesystem::remove(filePath, error))
            {
                return false;
            }
        }

        s_depotFileMap.erase(aPath);
    }

    return true;
}

void App::ResourceDepotService::RefreshFileCache()
{
    ScanDepotDir();
}
