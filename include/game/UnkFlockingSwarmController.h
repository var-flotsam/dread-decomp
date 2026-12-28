#pragma once

// CFlockingSwarmControllerComponent (0x468 bytes, by reflection; base CSwarmControllerComponent) as the
// hand-written files read it: the recorded positions with their lifetimes, the character class, the clocks,
// and every member's position and target. CRedenkiSwarmControllerComponent derives from it
// (game/UnkSwarmHold_b66a4.h). A placeholder layout: only the members those files touch are spelled out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkVec3_cs.h"
#include "types.h"

struct UnkSwarmClassHolder;  // the character class: its data (+0x10) lists the swarm's members

struct UnkFlockingSwarmController {
    void** vtable;
    u8 pad_0x8[0x88];
    base::global::CRntVector<base::math::CVector3D> positions;  // 0x90: recorded positions
    base::global::CRntVector<f32> lifetimes;                    // 0xb8: what is left of each one's life
    u8 pad_0xe0[0x8];
    UnkSwarmClassHolder* klass;  // 0xe8
    u8 pad_0xf0[0x1bc];
    f32 time;  // 0x2ac
    u8 pad_0x2b0[0x84];
    f32 cooldown;  // 0x334
    u8 pad_0x338[0x8];
    base::global::CRntVector<UnkVec3_cs> member_positions;  // 0x340
    base::global::CRntVector<UnkVec3_cs> member_targets;    // 0x368
    u32 mode;  // 0x390: CRedenkiSwarmControllerComponent picks its area by it
    u8 pad_0x394[0x468 - 0x394];
};
static_assert(__builtin_offsetof(UnkFlockingSwarmController, positions) == 0x90, "UnkFlockingSwarmController layout");
static_assert(__builtin_offsetof(UnkFlockingSwarmController, time) == 0x2ac, "UnkFlockingSwarmController layout");
static_assert(__builtin_offsetof(UnkFlockingSwarmController, member_targets) == 0x368,
              "UnkFlockingSwarmController layout");
static_assert(__builtin_offsetof(UnkFlockingSwarmController, mode) == 0x390, "UnkFlockingSwarmController layout");
static_assert(sizeof(UnkFlockingSwarmController) == 0x468, "UnkFlockingSwarmController layout");
