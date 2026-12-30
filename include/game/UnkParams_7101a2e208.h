#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/behaviortree/UnkOpt_l5a5b98.h"
#include "types.h"

// A block given to fn_71010c7e6c (vtable g_unk_7101a2e208, 3 at +0x38). UnkParams_71005958b4
// (game/UnkParams_71005958b4.h) is another view, with a constructor. UnkParams_7101a24b80 (game/UnkParams_7101a24b80.h)
// and UnkEffectParams_b0117 (game/UnkEffectParams_b0117.h) are ones with other vtables.
struct UnkParams_7101a2e208 {
    void** vtable;
    UnkOpt_l5a5b98<u32> field_0x8;
    UnkOpt_l5a5b98<u32> field_0x10;
    UnkOpt_l5a5b98<base::math::CVector3D> field_0x18;
    UnkOpt_l5a5b98<base::math::CVector3D> field_0x28;
    u32 field_0x38;
    u8 field_0x3c;
    bool field_0x3d;
};
static_assert(__builtin_offsetof(UnkParams_7101a2e208, field_0x38) == 0x38, "layout");
