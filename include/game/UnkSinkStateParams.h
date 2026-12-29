#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/behaviortree/UnkOpt_l5a5b98.h"
#include "types.h"

// The block sent to the effect sink (vtable g_unk_7101a24b80, kind 0).
struct UnkSinkStateParams {
    void** vtable;
    UnkOpt_l5a5b98<u32> field_0x8;
    UnkOpt_l5a5b98<f32> field_0x10;
    UnkOpt_l5a5b98<base::math::CVector3D> field_0x18;
    UnkOpt_l5a5b98<base::math::CVector3D> field_0x28;
    u32 kind;  // 0x38
};
static_assert(__builtin_offsetof(UnkSinkStateParams, kind) == 0x38, "UnkSinkStateParams layout");
