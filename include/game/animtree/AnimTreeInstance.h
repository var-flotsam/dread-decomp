#pragma once

// animtree::AnimTreeInstance: the running animation tree built from an animtree::CAnimTreeRes (tools/tu_map.py
// unit 399, 0x71002d4920-0x71002d5cec). The name is inferred, not the engine's: the class has no reflection
// descriptor, RTTI name or string. It describes what the constructor (fn_71002d4920) does: it takes a counted
// reference to a CAnimTreeRes, points the element's definition at the resource's tree definition (+0x58),
// creates every node and control the definition lists, owning them, connects the nodes, and adds the
// definition's root node as its own child. It is itself the tree's root node (an animtree::CAnimTreeNode; its
// destructor, fn_71002d52f0, ends in CAnimTreeNode's, fn_71002df74c), and every element of the tree has it as
// its CAnimTreeElement::owner (fn_71002dbb7c reads the skeleton through that pointer). Member names are
// inferred unless a note says otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstddef>

#include "base/UnkKeyedStrIds.h"
#include "base/UnkPairArrays.h"
#include "base/global/CRntVector.h"
#include "reflected/animtree/CAnimTreeNode.h"
#include "types.h"

struct UnkNodeOwner_ovb0138;
namespace animtree { class CAnimTreeControl; }
namespace animtree { class CAnimTreeRes; }
namespace engine::render::anim { class CSkeletalAnimTree; }

namespace animtree {
class AnimTreeInstance : public animtree::CAnimTreeNode {
public:
    // 0x68: the skeleton the tree animates. Zero after construction; fn_71002d589c sets it and, when the object at
    // its +0x228 has one at +0x50, hands that to the skeletal tree at +0x70 (fn_7100143644). The tree's
    // animated nodes give it to their bone filter's set-up (fn_710070d7f0) through fn_71002dbb7c.
    UnkNodeOwner_ovb0138* skeleton;
    // 0x70: the engine animation tree this one drives, owned: the constructor allocates 0x118 bytes and
    // builds an engine::render::anim::CSkeletalAnimTree there (fn_710014b810); the destructor deletes it.
    engine::render::anim::CSkeletalAnimTree* skeletal_anim_tree;
    // 0x78: the tree's nodes by name: node pointers at 0x78 and their CStrId names at 0x80, owned
    // (fn_71002d4f58 creates each node that is an animtree::CAnimTreeNode; the destructor deletes them).
    UnkKeyedStrIds nodes;
    // 0xa0: the tree's controls, owned (fn_71002d5070 creates each one that is an animtree::CAnimTreeControl).
    base::global::CRntVector<animtree::CAnimTreeControl*> controls;
    // 0xc8: the nodes that are animtree::CAnimatedNode (keys) with their definitions' +0x30 (values).
    base::UnkPairArrays animated_nodes;
    // 0xf0: those of the nodes at 0xc8 whose global weight is above zero: fn_71002df844 recomputes a node's
    // weight and has it added (fn_71002d2740) or removed (fn_71002d288c) when that changes; fn_71002d5698
    // empties the arrays.
    base::UnkPairArrays field_0xf0;
    // 0x118: the resource the tree was built from; the tree holds a reference (its count is at +0x54).
    animtree::CAnimTreeRes* res;
};
}  // namespace animtree
static_assert(sizeof(animtree::AnimTreeInstance) == 0x120, "animtree::AnimTreeInstance size");
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
static_assert(offsetof(animtree::AnimTreeInstance, skeleton) == 0x68, "animtree::AnimTreeInstance::skeleton");
static_assert(offsetof(animtree::AnimTreeInstance, skeletal_anim_tree) == 0x70, "animtree::AnimTreeInstance::skeletal_anim_tree");
static_assert(offsetof(animtree::AnimTreeInstance, nodes) == 0x78, "animtree::AnimTreeInstance::nodes");
static_assert(offsetof(animtree::AnimTreeInstance, controls) == 0xa0, "animtree::AnimTreeInstance::controls");
static_assert(offsetof(animtree::AnimTreeInstance, animated_nodes) == 0xc8, "animtree::AnimTreeInstance::animated_nodes");
static_assert(offsetof(animtree::AnimTreeInstance, field_0xf0) == 0xf0, "animtree::AnimTreeInstance::field_0xf0");
static_assert(offsetof(animtree::AnimTreeInstance, res) == 0x118, "animtree::AnimTreeInstance::res");
#pragma GCC diagnostic pop
