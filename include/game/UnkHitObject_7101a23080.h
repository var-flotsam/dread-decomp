#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CAbilityMultiLockon.h"
#include "game/UnkHitWithoutRefs.h"
#include "types.h"

// An object with a hit at +0x8 (vtable g_unk_7101a23080).
struct UnkHitObject_7101a23080 {
    void** vtable;
    UnkHitWithoutRefs hit;
    bool field_0x38;
    u32 field_0x3c;
    base::math::CVector3D field_0x40;
    u64 field_0x50;

    explicit UnkHitObject_7101a23080(const base::math::CVector3D& from) {
        vtable = g_unk_7101a23080 + 2;
        field_0x38 = false;
        field_0x40 = from;
        field_0x50 = 0;
    }
};
static_assert(__builtin_offsetof(UnkHitObject_7101a23080, field_0x40) == 0x40, "UnkHitObject_7101a23080 layout");
