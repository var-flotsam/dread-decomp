#pragma once

// The 0x118-byte record of unit 2566's keyed array (CMinimapManager::CTunableMinimapManager), shared by its copy
// constructor (fn_7100eae14c), its copy assignment (fn_7100eae540) and the records' own constructors
// (src/game_aca57c/fn_7100eac4c8.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkVec2.h"
#include "types.h"

struct UnkBounds_leae14c {
    UnkVec2 min;
    UnkVec2 max;
};

// The values a curve runs between and how long it takes.
struct UnkCurveRange_leae14c {
    f32 off_value;
    f32 on_value;
    f32 duration;
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings_leae14c {
    UnkCurveRange_leae14c range;
    UnkBufferString<0x20, g_unk_7101a1b5a0> modifiers;  // 0x10
    u32 mode;                                           // 0x78
};

// UnkTimedCurve's layout, with its string whole.
struct UnkCurve_leae14c {
    f32 start;
    f32 field_0x4;
    f32 duration;
    f32 delta;
    f32 time;
    alignas(8) base::global::CRntString modifiers;  // 0x18
    f32 end;                          // 0x48
};

// A curve that runs between an off and an on value (as fn_7100eb7358 drives it).
struct UnkModifier_leae14c {
    UnkCurve_leae14c curve;
    UnkCurveSettings_leae14c settings;  // 0x50
    f32 value;                          // 0xd0
    bool forward;                       // 0xd4
    bool on;                            // 0xd5
};
static_assert(sizeof(UnkModifier_leae14c) == 0xd8, "UnkModifier_leae14c layout");

// The ids are copied, or taken over by the move, as their type says.
template <class Id>
struct UnkRecord118T_leae14c {
    u32 field_0x0;
    s32 field_0x4;
    Id field_0x8;
    Id field_0x10;
    Id field_0x18;
    u32 field_0x20;
    UnkVec2 field_0x24;
    UnkBounds_leae14c bounds;   // 0x2c
    UnkModifier_leae14c field_0x40;
};
using UnkRecord118_leae14c = UnkRecord118T_leae14c<base::global::CStrId>;
static_assert(sizeof(UnkRecord118_leae14c) == 0x118, "UnkRecord118_leae14c layout");
