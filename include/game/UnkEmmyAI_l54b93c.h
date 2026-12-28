#pragma once

// The E.M.M.I. AI component's layout as unit 811 (fn_710054b4b0, fn_710054b93c) uses it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkEmmyScaledPoint.h"
#include "types.h"

struct UnkEmmyAI_l54b93c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14b84 - 0x38];
    base::math::Vector3 effectPos;  // 0x14b84
    u8 pad_0x14b90[0x29ee0 - 0x14b90];
    UnkEmmyScaleSource* source;  // 0x29ee0
    u8 pad_0x29ee8[0x29f04 - 0x29ee8];
    f32 timer;  // 0x29f04
    u8 pad_0x29f08[0x2a010 - 0x29f08];
    u32 material;  // 0x2a010
    u8 pad_0x2a014[0xc];
    base::math::CVector4D color;  // 0x2a020
    u32 material2;  // 0x2a030
};
static_assert(__builtin_offsetof(UnkEmmyAI_l54b93c, source) == 0x29ee0, "UnkEmmyAI_l54b93c layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l54b93c, color) == 0x2a020, "UnkEmmyAI_l54b93c layout");
