#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkShakRecord_A4_b71 {
    u8 unk_0x0[0x18];
    base::RefCounted* ref;
};

struct UnkShakArray_A4_b71 {
    UnkShakRecord_A4_b71* data;
    u32 count;
};

struct UnkShakernautAI_l6a6eac : base::reflection::ReflectedObject {
    u8 pad_0x8[0x30 - 0x8];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x121e - 0x38];
    bool check_pending;  // 0x121e
    u8 pad_0x121f[0x1];
    bool field_0x1220;
    u8 pad_0x1221[0x1468a - 0x1221];
    bool turned;  // 0x1468a
    u8 pad_0x1468b[0x146d0 - 0x1468b];
    u8 field_0x146d0[0x68];
    u8 field_0x14738[0x68];
    u8 pad_0x147a0[0x14808 - 0x147a0];
    f32 field_0x14808;
    f32 field_0x1480c;
    base::math::CVector2D facing;  // 0x14810
    UnkShakArray_A4_b71 field_0x14818;
    u8 pad_0x14828[0x18];
    UnkShakArray_A4_b71 field_0x14840;
    u8 pad_0x14850[0x1488c - 0x14850];
    bool facing_back;  // 0x1488c
    bool alt;          // 0x1488d
    u8 pad_0x1488e[0x148a0 - 0x1488e];
    bool turn_pending;    // 0x148a0
    bool turn_requested;  // 0x148a1
    bool side;            // 0x148a2: which side the spot found is on
};
static_assert(__builtin_offsetof(UnkShakernautAI_l6a6eac, field_0x14840) == 0x14840, "layout");
static_assert(__builtin_offsetof(UnkShakernautAI_l6a6eac, side) == 0x148a2, "layout");
