#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkActor;
struct UnkGrappleActor_l99b5b8;
struct UnkGrappleFollower_l99b5b8;
struct UnkGrappleHold_l99b5b8;

struct UnkGrappleComponent_l99b5b8 {
    u8 pad_0x0[0x30];
    UnkGrappleActor_l99b5b8* actor;  // 0x30
};

struct UnkGrappleMachine_l99b5b8 {
    u8 pad_0x0[0x8];
    UnkGrappleComponent_l99b5b8* component;  // 0x8
};

struct UnkActor1449 {
    u8 pad_0x0[0x8];
    UnkGrappleMachine_l99b5b8* machine;  // 0x8
    u8 pad_0x10[0x38 - 0x10];
    struct {
        u8 pad_0x0[0x30];
        UnkActor* field_0x30;
    }* field_0x38;
    u8 pad_0x40[0xb18 - 0x40];
    UnkGrappleHold_l99b5b8* hold;  // 0xb18
    base::math::Matrix44 turn;     // 0xb20: what is left to turn
    f32 turn_time;                 // 0xb60
    f32 time_left;                 // 0xb64
    f32 direction[3];              // 0xb68
    u8 pad_0xb74[0xb88 - 0xb74];
    UnkGrappleFollower_l99b5b8* follower;  // 0xb88
};
static_assert(__builtin_offsetof(UnkActor1449, field_0x38) == 0x38, "layout");
static_assert(__builtin_offsetof(UnkActor1449, turn) == 0xb20, "layout");
static_assert(__builtin_offsetof(UnkActor1449, follower) == 0xb88, "layout");
