#include "SerializationService.hpp"
#include "Red/Serialization.hpp"

void App::SerializationService::OnBootstrap()
{
    HookBefore<Raw::DeferredDataBuffer::Serialize>(&Red::ResourceSerializer::WriteDeferredDataBuffer).OrThrow();

    Red::ResourceSerializer::SetResourcePathResolver([](uint64_t aPathHash) -> std::string {
        return s_pathRegistry->ResolvePath(aPathHash);
    });

    s_pathRegistry = Resolve<ResourcePathRegistry>();
}
