#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// Another view of animtree::CSamusLegsBoneControlDef (reflected/animtree/CSamusLegsBoneControlDef.h), with its
// assignment (its refl_CopyAssign, fn_71002e9464, and its refl_MoveAssign, fn_71002e9518).
struct UnkSamusLegsBoneControlDef_71002e9464 {
    u8 pad_0x0[8];
    base::global::CStrId sName;
    u64 field_0x10;
    u64 field_0x18;
    u64 field_0x20;
    u64 field_0x28;
    u32 field_0x30;

    UnkSamusLegsBoneControlDef_71002e9464& operator=(const UnkSamusLegsBoneControlDef_71002e9464& other) {
        if (this == &other)
            return *this;
        sName = other.sName;
        field_0x10 = other.field_0x10;
        u64 t18 = other.field_0x18;
        u64 t20 = other.field_0x20;
        u64 t28 = other.field_0x28;
        u32 t30 = other.field_0x30;
        field_0x30 = t30;
        field_0x28 = t28;
        field_0x20 = t20;
        field_0x18 = t18;
        return *this;
    }
};
static_assert(sizeof(UnkSamusLegsBoneControlDef_71002e9464) == 0x38, "layout");
