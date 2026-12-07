#pragma once

#include "App/Environment.hpp"

namespace App
{
inline std::filesystem::path ResolveSandboxPath(const std::filesystem::path& aRoot, const std::filesystem::path& aPath)
{
    if (aPath.empty())
    {
        return {};
    }

    std::error_code error;
    auto target = std::filesystem::weakly_canonical(aRoot / aPath, error);

    if (error)
    {
        return {};
    }

    auto [rootEnd, targetEnd] = std::mismatch(aRoot.begin(), aRoot.end(), target.begin(), target.end());

    if (rootEnd != aRoot.end())
    {
        return {};
    }

    return target;
}

inline std::filesystem::path ResolveGamePath(const std::filesystem::path& aPath)
{
    return ResolveSandboxPath(Env::GameDir(), aPath);
}

inline bool GameFileExists(const Red::ScriptRef<Red::CString>& aPath)
{
    auto path = ResolveGamePath(aPath.ref->c_str());

    std::error_code error;
    return std::filesystem::exists(path, error);
}
}

RTTI_DEFINE_GLOBALS({
    RTTI_FUNCTION(App::GameFileExists);
});
