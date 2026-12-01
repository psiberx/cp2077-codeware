#pragma once

namespace App
{
struct CookedGenericProxyMeshNodeEx : Red::worldCookedGenericProxyMeshNode
{
    [[nodiscard]] int32_t GetInnerNodeCount()
    {
        auto innerNodes = GetInnerNodes();

        return static_cast<int32_t>(innerNodes.Size());
    }

    [[nodiscard]] Red::ScriptRef<Red::worldCookedGenericProxyMeshInnerNode> GetInnerNode(int32_t aIndex)
    {
        auto innerNodes = GetInnerNodes();

        if (aIndex < 0 || aIndex >= innerNodes.Size())
            return {};

        return {innerNodes[aIndex]};
    }
};
}

RTTI_EXPAND_CLASS(Red::worldCookedGenericProxyMeshNode, App::CookedGenericProxyMeshNodeEx, {
    RTTI_METHOD(GetInnerNodeCount);
    RTTI_METHOD(GetInnerNode);
});

RTTI_DEFINE_CLASS(Red::worldCookedGenericProxyMeshInnerNode, {
    RTTI_PARENT(Red::worldCookedMeshInnerNode);
    RTTI_PROPERTY(nbNodesUnderProxy);
    RTTI_PROPERTY(nearAutoHideDistance);
});
