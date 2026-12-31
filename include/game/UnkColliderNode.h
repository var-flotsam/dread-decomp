#pragma once

// A collider group or a collider as far as the collision component's code (unit 1319, CCollisionComponent)
// and src/game/UnkTU365/fn_7100289ec0.cpp touch them: the owner and name a group is created with
// (fn_71008625a0; the group is the 0x330-byte object fn_7100d45754 constructs,
// game::logic::collision::CColliderGroup by its class getter's reflection), the groups a collider is in,
// the colliders a group holds, a flag word the members' vf_0x58 adds to and two flags passed on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkColliderNode {
    void** vtable;
    u8 pad_0x8[8];
    void* owner;                    // 0x10
    s64 name_key;                   // 0x18: the name's CRC-64
    base::global::CStrId name;      // 0x20
    u8 field_0x28;
    u8 pad_0x29[0x3b];
    u32 flags;  // 0x64
    u8 pad_0x68[3];
    bool field_0x6b;
    u8 pad_0x6c[0xb8];
    base::UnkCountedArray<UnkColliderNode*, 7> children;  // 0x124
    u32 pad_0x160;
    base::UnkCountedArray<UnkColliderNode*, 1> parents;  // 0x164 (in a collider)

    void vf_0x18() { reinterpret_cast<void (*)(UnkColliderNode*)>(vtable[0x18 / 8])(this); }
    u32 vf_0x58() { return reinterpret_cast<u32 (*)(UnkColliderNode*)>(vtable[0x58 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkColliderNode, name) == 0x20, "UnkColliderNode placeholder layout");
static_assert(__builtin_offsetof(UnkColliderNode, children) == 0x124, "UnkColliderNode placeholder layout");
static_assert(__builtin_offsetof(UnkColliderNode, parents) == 0x164, "UnkColliderNode placeholder layout");
