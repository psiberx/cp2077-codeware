#pragma once

namespace Raw::WorldNode
{
constexpr auto GetBoundingBox = Core::RawVFunc<
    /* addr = */ 0x108,
    /* type = */ void (Red::worldNode::*)(Red::Box& aBox)>();

constexpr auto GetDynamicBoundingBox = Core::RawVFunc<
    /* addr = */ 0x110,
    /* type = */ void (Red::worldNode::*)(Red::Box& aBox)>();
}

// namespace Raw::WorldCollisionNode
// {
// using Actors = Core::OffsetPtr<0x38, Red::Span<Red::CollisionActor>>;
// using Shapes = Core::OffsetPtr<0x48, Red::Span<Red::CollisionShape>>;
// }
//
// namespace Raw::WorldInstancedMeshNode
// {
// using Bounds = Core::OffsetPtr<0x50, Red::DynArray<Red::Box>>;
// }
//
// namespace Raw::WorldInstancedOccluderNode
// {
// using Instances = Core::OffsetPtr<0x38, Red::DynArray<Red::Matrix>>;
// }
