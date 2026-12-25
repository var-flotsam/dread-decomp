#pragma once

// base::animation::CAnimationSkeletonTransformer's object (0x60 bytes), as its constructor, copy and
// assignment (src/base/animation/CAnimationSkeletonTransformer/CAnimationSkeletonTransformer_Ctor_b49.cpp)
// and the bone walk (CAnimationSkeletonTransformer_VisitBone_l005c98.cpp) use it: a shared pointer, plain
// fields copied as one block, and a member at 0x28 built, copied and assigned out of line.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/animation/CAnimationSkeletonTransformer.h"
#include "base/animation/UnkSkeletonTransformerMember_b49a1.h"
#include "game/UnkNamedNodeMap.h"
#include "types.h"

// The vtable, stored by every constructor (copies included) and left alone by assignment.
struct UnkSkeletonTransformerBase_b49a1 {
    char* vtable;

    UnkSkeletonTransformerBase_b49a1() : vtable(g_unk_7101a190e8 + 0x10) {}
    UnkSkeletonTransformerBase_b49a1(const UnkSkeletonTransformerBase_b49a1&) : vtable(g_unk_7101a190e8 + 0x10) {}
    UnkSkeletonTransformerBase_b49a1& operator=(const UnkSkeletonTransformerBase_b49a1&) { return *this; }
};

// The members, with the implicit copy and assignment: the plain fields are copied as one block
// (the implicit copy's memcpy, up to the last field).
struct UnkSkeletonTransformerData_b49a1 : UnkSkeletonTransformerBase_b49a1 {
    std::shared_ptr<void> shared;
    // The skeleton: its bones by the keys of their names.
    UnkNamedNodeMapOwner* skeleton;  // 0x18
    u16 field_0x20;
    u8 field_0x22;
    UnkSkeletonTransformerMember_b49a1 member_0x28;

    UnkSkeletonTransformerData_b49a1() : skeleton(nullptr), field_0x20(0), field_0x22(1), member_0x28(0) {}
};

// Assignment skips self-assignment, then assigns the members.
struct UnkSkeletonTransformer_b49a1 : UnkSkeletonTransformerData_b49a1 {
    UnkSkeletonTransformer_b49a1() {}
    UnkSkeletonTransformer_b49a1(const UnkSkeletonTransformer_b49a1& other) = default;

    UnkSkeletonTransformer_b49a1& operator=(const UnkSkeletonTransformer_b49a1& other) {
        if (this != &other)
            UnkSkeletonTransformerData_b49a1::operator=(other);
        return *this;
    }
};
static_assert(sizeof(UnkSkeletonTransformer_b49a1) == 0x60, "UnkSkeletonTransformer_b49a1 layout");
