// UnkTU211: reads one of two 16-byte colour records of an indexed entry into a colour; false when the
// selector names neither (the colour is then zero).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU211.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkColorEntry_l1934e0 {
    u8 pad_0x0[0x14c];
    UnkVector4D colorsB_0x14c[1];
    u8 pad_0x15c[0x240 - 0x15c - 0x0];
    UnkVector4D colorsA_0x240[1];
};

struct UnkColorOwner_l1934e0 {
    u8 pad_0x0[0x40];
    UnkColorEntry_l1934e0** entries_0x40;
};

// Assigns a copy of the colour (the record is copied before the assignment).
static inline void AssignCopy(CVector4D& dest, UnkVector4D value) {
    Assign(dest, value);
}

// Takes the entry list as its sibling fn_7100193410 (game/UnkTU211.h) does.
// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_71001934e0(UnkEntryListA1_134* list, u32 entryIndex, u32 colorIndex, base::color::CColor4F* out,
                   u32 selector) {
    UnkColorOwner_l1934e0* self = reinterpret_cast<UnkColorOwner_l1934e0*>(list);
    CVector4D color = {0.0f, 0.0f, 0.0f, 0.0f};
    UnkColorEntry_l1934e0* entry = self->entries_0x40[entryIndex];
    bool found;
    if (selector == 0) {
        AssignCopy(color, entry->colorsA_0x240[colorIndex]);
        found = true;
    } else if (selector == 1) {
        AssignCopy(color, entry->colorsB_0x14c[colorIndex]);
        found = true;
    } else {
        found = false;
    }
    fn_7100030938(out, 0, color.x, color.y, color.z, color.w);
    return found;
}
