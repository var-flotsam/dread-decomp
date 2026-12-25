// SaveListFlagsToPreviousAndOptionallyClear's unit (218): copies one of an entry's vectors out, from one of
// two sets (kind 0: +0x240, kind 1: +0x14c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/UnkSlots.h"
#include "types.h"

using base::math::CVector4D;

// Copied by a constructor that initializes each member.
struct UnkSlotVector_l1997c8 {
    f32 x, y, z, w;
    UnkSlotVector_l1997c8(const UnkSlotVector_l1997c8& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct UnkSlotEntry_l1997c8 {
    u8 pad_0x0[0x14c];
    UnkSlotVector_l1997c8 targets[4];  // 0x14c
    u8 pad_0x18c[0xb4];
    UnkSlotVector_l1997c8 colors[4];   // 0x240
};

struct UnkSlotTable_l1997c8 {
    u8 pad_0x0[0x48];
    UnkSlotEntry_l1997c8** entries;
};

bool fn_71001997c8(void* table, u32 id, u32 kind, CVector4D* out, u32 mode) {
    const UnkSlotEntry_l1997c8* entry = static_cast<UnkSlotTable_l1997c8*>(table)->entries[id];
    switch (mode) {
    case 0: {
        UnkSlotVector_l1997c8 v = entry->colors[kind];
        fn_710007b518(out, reinterpret_cast<const CVector4D*>(&v));
        break;
    }
    case 1: {
        UnkSlotVector_l1997c8 v = entry->targets[kind];
        fn_710007b518(out, reinterpret_cast<const CVector4D*>(&v));
        break;
    }
    }
    return true;
}
