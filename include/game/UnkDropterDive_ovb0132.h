#pragma once

// CDropterDiveAttack (tools/tu_map.py unit 778): the attack's layout as its start and its update use it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkActor;

struct UnkDropterDive_ovb0132 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    f32 reach;                    // 0x30: the squared distance that counts as there
    f32 point[3];                 // 0x34: owner position on entering dive state 1
    base::math::CVector3D start;  // 0x40: the owner's position when the dive started
    f32 dive_dir[3];              // 0x4c: the dive's direction
    base::math::CVector3D dir;    // 0x58: the flat direction to the target when the dive started
    s32 state;                    // 0x64
    bool blocked;                 // 0x68
};
static_assert(__builtin_offsetof(UnkDropterDive_ovb0132, dir) == 0x58, "UnkDropterDive_ovb0132 layout");
static_assert(__builtin_offsetof(UnkDropterDive_ovb0132, blocked) == 0x68, "UnkDropterDive_ovb0132 layout");
