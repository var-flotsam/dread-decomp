#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkPart48.h"
#include "game/UnkTU83.h"
#include "game/UnkU16Array.h"
#include "types.h"

inline UnkPart48::UnkPart48(const UnkPart48& other) { fn_71000cbae4(this, &other); }

// The 0x60-byte element of the arrays fn_7100e5493c copies, also what fn_7100e44f58 finds by key: two arrays and
// four floats. UnkFreedVectorPair (base/UnkFreedVectorPair.h), UnkArrayPair_7100e52f60
// (game/UnkArrayPair_7100e52f60.h) and UnkBoundsRec_b0223 below are other views of it; UnkVectorPair
// (game/UnkVectorPair.h) and UnkArrayRecord60 (game/UnkArrayRecord60.h) have the same layout.
struct UnkRecord60_7100e5493c {
    UnkPart48 field_0x0;
    UnkU16Array field_0x28;
    // Floats (a bounds' minimum and maximum, by the defaults), copied as words.
    u32 field_0x50 = 0x7f7fffff;  // FLT_MAX
    u32 field_0x54 = 0x7f7fffff;
    u32 field_0x58 = 0xff7fffff;  // -FLT_MAX
    u32 field_0x5c = 0xff7fffff;

    UnkRecord60_7100e5493c() = default;

    UnkRecord60_7100e5493c(const UnkRecord60_7100e5493c& other)
        : field_0x0(other.field_0x0), field_0x28(other.field_0x28), field_0x50(other.field_0x50),
          field_0x54(other.field_0x54), field_0x58(other.field_0x58), field_0x5c(other.field_0x5c) {}
    UnkRecord60_7100e5493c(UnkRecord60_7100e5493c&& other)
        : field_0x0(static_cast<UnkPart48&&>(other.field_0x0)),
          field_0x28(static_cast<UnkU16Array&&>(other.field_0x28)), field_0x50(other.field_0x50),
          field_0x54(other.field_0x54), field_0x58(other.field_0x58), field_0x5c(other.field_0x5c) {}
};
static_assert(sizeof(UnkRecord60_7100e5493c) == 0x60, "UnkRecord60_7100e5493c layout");

// The record as the code that fills its first array and takes the 2D bounds of the points sees it.
struct UnkBoundsRec_b0223 {
    base::math::CVector3D* points;  // 0x0
    u32 count;                      // 0x8
    u8 unk_0xc[0x1c];
    u8 field_0x28[0x28];
    base::math::CVector2D min;  // 0x50
    base::math::CVector2D max;  // 0x58
};
static_assert(sizeof(UnkBoundsRec_b0223) == 0x60, "UnkBoundsRec_b0223 layout");
