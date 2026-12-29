// UnkTU211: sets one of two colour sets (selector 0 or 1) of an owner from a vector, mirroring it into the
// indexed entry's colours and into the vector of the target bound there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/UnkSlotRecord252.h"
#include "game/UnkTU211.h"
#include "types.h"

using base::math::CVector4D;

struct UnkColorOwner {
    u8 pad_0x0[0x40];
    UnkSlotRecord252** entries_0x40;
    u8 pad_0x48[0xcc - 0x48];
    CVector4D colorsB_0xcc[10];
    CVector4D colorsA_0x16c[10];
};
static_assert(__builtin_offsetof(UnkColorOwner, colorsA_0x16c) == 0x16c, "UnkColorOwner layout");

bool fn_7100193410(UnkEntryListA1_134* list, u32 entryIndex, u32 colorIndex,
                   const base::math::UnkVector4D& colorRef, u32 selector) {
    UnkColorOwner* self = reinterpret_cast<UnkColorOwner*>(list);
    const CVector4D* color = &colorRef;
    UnkSlotRecord252* entry = self->entries_0x40[entryIndex];
    if (selector == 0) {
        CVector4D* own = &self->colorsA_0x16c[colorIndex];
        Assign(*own, *color);
        Assign(entry->field_0x240[colorIndex], *own);
        if (UnkColorTarget252* target = entry->field_0x2e0[colorIndex])
            *target->color = *own;
        return true;
    }
    if (selector == 1) {
        CVector4D* own = &self->colorsB_0xcc[colorIndex];
        Assign(*own, *color);
        Assign(entry->field_0x14c[colorIndex], *own);
        if (UnkColorTarget252* target = entry->field_0x1f0[colorIndex])
            *target->color = *own;
        return true;
    }
    return false;
}
