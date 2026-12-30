#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkCollider_ld45fd8;

// What fn_7100d45fd8 returns, by value; UnkCollisionRecord (game/UnkCollisionRecord.h) and UnkCollisionRecord_l864374
// (game/UnkCollisionRecordView.h) are other views.
struct UnkBlock_7100d45fd8 {
    base::global::CStrId field_0x0;
    base::global::CStrId field_0x8;
    base::global::CStrId field_0x10;
    u16 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    UnkCollider_ld45fd8* field_0x28;

    UnkBlock_7100d45fd8(const base::global::CStrId& a, const base::global::CStrId& b,
                                 const base::global::CStrId& c, u32 d, UnkCollider_ld45fd8* e)
        : field_0x0(a), field_0x8(b), field_0x10(c), field_0x18(1), field_0x1c(0), field_0x20(d), field_0x28(e) {}
};
static_assert(sizeof(UnkBlock_7100d45fd8) == 0x30, "UnkBlock_7100d45fd8 layout");
