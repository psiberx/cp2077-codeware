#pragma once

namespace App
{
inline Red::CName HashToName(uint64_t aValue)
{
    return aValue;
}

inline uint64_t NameToHash(Red::CName aName)
{
    return aName;
}
}

RTTI_DEFINE_GLOBALS({
    RTTI_FUNCTION(App::HashToName);
    RTTI_FUNCTION(App::NameToHash);
});
