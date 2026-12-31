// UnkTU211: reads one of two 16-byte colour records of an indexed entry into a colour; false when the
// selector names neither (the colour is then zero).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU211.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::math::CVector4D;

// Copied by a constructor that initializes each member.
struct UnkSlotVector_l1934e0 {
    f32 x, y, z, w;
    UnkSlotVector_l1934e0(const UnkSlotVector_l1934e0& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct UnkColorEntry_l1934e0 {
    u8 pad_0x0[0x14c];
    UnkSlotVector_l1934e0 colorsB_0x14c[4];
    u8 pad_0x18c[0xb4];
    UnkSlotVector_l1934e0 colorsA_0x240[4];
};

struct UnkColorOwner_l1934e0 {
    u8 pad_0x0[0x40];
    UnkColorEntry_l1934e0** entries_0x40;
};

// Copies one of an entry's vectors out, from one of two sets; false for another selector.
static inline bool GetSlotVector_l1934e0(const UnkColorEntry_l1934e0* entry, u32 index, CVector4D* out, u32 selector) {
    switch (selector) {
    case 0: {
        UnkSlotVector_l1934e0 v = entry->colorsA_0x240[index];
        fn_710007b518(out, reinterpret_cast<const CVector4D*>(&v));
        return true;
    }
    case 1: {
        UnkSlotVector_l1934e0 v = entry->colorsB_0x14c[index];
        fn_710007b518(out, reinterpret_cast<const CVector4D*>(&v));
        return true;
    }
    }
    return false;
}

// Takes the entry list as its sibling fn_7100193410 (game/UnkTU211.h) does.
bool fn_71001934e0(UnkEntryListA1_134* list, u32 entryIndex, u32 colorIndex, base::color::CColor4F* out,
                   u32 selector) {
    UnkColorOwner_l1934e0* self = reinterpret_cast<UnkColorOwner_l1934e0*>(list);
    CVector4D color = {0.0f, 0.0f, 0.0f, 0.0f};
    bool found = GetSlotVector_l1934e0(self->entries_0x40[entryIndex], colorIndex, &color, selector);
    fn_7100030938(out, 0, color.x, color.y, color.z, color.w);
    return found;
}
