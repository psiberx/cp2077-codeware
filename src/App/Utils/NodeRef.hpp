#pragma once

#include "Red/Shared/NodeRef.hpp"

namespace App
{
inline Red::NodeRef CreateNodeRef(Red::ScriptRef<Red::CString>& aReference)
{
    Red::NodeRef nodeRef{};
    Red::StringView nodeRefStr{*aReference.ref};
    Raw::NodeRef::Create(nodeRef, nodeRefStr);

    return nodeRef;
}

inline Red::NodeRef HashToNodeRef(uint64_t aRef)
{
    return aRef;
}

inline uint64_t NodeRefToHash(Red::NodeRef aRef)
{
    return aRef;
}
}

RTTI_DEFINE_GLOBALS({
    RTTI_FUNCTION(App::CreateNodeRef);
    RTTI_FUNCTION(App::HashToNodeRef);
    RTTI_FUNCTION(App::NodeRefToHash);
});
