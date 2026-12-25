#pragma once

// Samus's movement as the per-frame update (UnkTU1501_Update_l9e13b4.cpp) and its gravity step
// (UnkTU1501_Gravity_l9e29ec.cpp) see it. Only the members those touch are spelled out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"
#include "base/math/Vector3.h"

struct UnkAnimationComponent;
struct UnkMeleeComponent;

struct UnkOwner_l9e13b4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2f8 - 0x228];
    UnkMeleeComponent* melee;  // 0x2f8
};
static_assert(__builtin_offsetof(UnkOwner_l9e13b4, melee) == 0x2f8, "layout");

struct UnkReaction_l9e13b4;
struct UnkReactionVtable_l9e13b4 {
    void* slots[0x98 / 8];
    void (*vf_0x98)(UnkReaction_l9e13b4* self);
};
struct UnkReaction_l9e13b4 {
    UnkReactionVtable_l9e13b4* vtable;
};

// The moving body: a word, then its transform.
struct UnkBody_l9e13b4 {
    u32 field_0x0;
    Transform xform;
};

// What the eased value's target comes from.
struct UnkTargetSource_l9e13b4 {
    u8 pad_0x0[0xc4];
    f32 target;
};

// The jump state (+0x2300): whether the ignore-jump track holds, what reacts when it ends, and a
// timer counting up to its limit.
struct UnkJumpState_l9e13b4 {
    bool ignore_jump;
    u8 pad_0x1[0x8 - 0x1];
    bool field_0x8;  // the movement's +0x2308
    u8 pad_0x9[0xa08 - 0x9];
    UnkReaction_l9e13b4* reaction;  // 0xa08
    u8 pad_0xa10[0x2e90 - 0xa10];
    f32 field_0x2e90;
    f32 field_0x2e94;
    u8 pad_0x2e98[4];
    f32 limit;  // 0x2e9c
    f32 time;   // 0x2ea0
};

struct UnkVec3_l9e29ec {
    f32 x, y, z;
};

struct UnkSamusMovement_l9e13b4;
struct UnkSamusMovementVtable_l9e13b4 {
    void* slots[0x180 / 8];
    bool (*vf_0x180)(UnkSamusMovement_l9e13b4* self);
};

struct UnkSamusMovement_l9e13b4 {
    UnkSamusMovementVtable_l9e13b4* vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkOwner_l9e13b4* owner;  // 0x30
    u8 pad_0x38[0x84 - 0x38];
    base::math::Vector3 position;  // 0x84
    base::math::Vector3 angle;     // 0x90
    u8 pad_0x9c[0xf9 - 0x9c];
    bool field_0xf9;
    u8 pad_0xfa[0x128 - 0xfa];
    u8 contact[0x1dc - 0x128];  // 0x128
    f32 field_0x1dc;            // 0x1dc
    u8 pad_0x1e0[0x200 - 0x1e0];
    f32 air_time;  // 0x200
    u8 pad_0x204[4];
    UnkVec3_l9e29ec velocity;  // 0x208
    u8 pad_0x214[0x280 - 0x214];
    UnkBody_l9e13b4 body;  // 0x280
    u8 pad_0x2e0[0x3a8 - 0x2e0];  // the body's end, unused here
    bool sliding;               // 0x3a8
    u8 pad_0x3a9[0x6f4 - 0x3a9];
    bool field_0x6f4;
    u8 pad_0x6f5[0x2290 - 0x6f5];
    f32 value;        // 0x2290: eased towards its target; scales gravity
    f32 next_value;   // 0x2294
    f32 value_time;   // 0x2298
    f32 value_rate;   // 0x229c
    f32 target_rate;  // 0x22a0
    u8 pad_0x22a4[0x22fa - 0x22a4];
    bool field_0x22fa;
    u8 pad_0x22fb[0x2300 - 0x22fb];
    UnkJumpState_l9e13b4 jump;  // 0x2300
    u8 pad_0x51a8[0x51cc - 0x51a8];  // the jump state is padded to 8
    bool field_0x51cc;
    u8 pad_0x51cd[3];
    f32 field_0x51d0;
    u8 pad_0x51d4[0x5368 - 0x51d4];
    f32 field_0x5368;
    u8 pad_0x536c[0x5458 - 0x536c];
    UnkTargetSource_l9e13b4* target_source;
};
static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, body) == 0x280, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, value) == 0x2290, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, jump) == 0x2300, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, field_0x51cc) == 0x51cc, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, field_0x51d0) == 0x51d0, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, field_0x5368) == 0x5368, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, target_source) == 0x5458, "layout");

static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, velocity) == 0x208, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, sliding) == 0x3a8, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e13b4, field_0x22fa) == 0x22fa, "layout");
