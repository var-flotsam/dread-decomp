#pragma once

// A particle-style emitter (tools/tu_map.py unit 209, no reliable name).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkEmitterOwner_b0253;

struct UnkEmitter_b0253 {
    void** vtable;  // 0x0
    UnkEmitterOwner_b0253* owner;  // 0x8
    f32 time;      // 0x10
    f32 field_0x14;  // 0x14
    f32 field_0x18;  // 0x18
    base::math::Matrix44 matrix;  // 0x1c
    base::math::Vector3 translation;  // 0x5c
    base::math::Vector3 field_0x68;   // 0x68
    f32 start;       // 0x74
    f32 duration;    // 0x78
    f32 field_0x7c;  // 0x7c
    f32 field_0x80;  // 0x80
    f32 field_0x84;  // 0x84
    f32 field_0x88;  // 0x88
    f32 field_0x8c;  // 0x8c
    f32 field_0x90;  // 0x90
    u8 active;       // 0x94
};
static_assert(__builtin_offsetof(UnkEmitter_b0253, active) == 0x94, "UnkEmitter_b0253 layout");
