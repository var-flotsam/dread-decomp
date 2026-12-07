// CBillboardComponent: collects the active items (0x148-byte entries at +0x50) into a vector and sorts
// them by distance from a point (fn_710072a110). Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "../../../src/game_s7/UnkIter.h"
#include "types.h"

struct UnkObj_710072a110;

struct UnkNearer_710072a110 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkBillboardItem_l7294d4 {
    u8 pad_0x0[0x24];
    u8 active;  // 0x24
    u8 pad_0x25[0x148 - 0x25];
};

struct UnkBillboardComponent_l7294d4 {
    u8 pad_0x0[0x50];
    UnkBillboardItem_l7294d4* items;  // 0x50
    u8 pad_0x58[0x110 - 0x58];
    s32 item_count;  // 0x110
};

struct UnkPoint_l7294d4 {
    f32 x;
    f32 y;
    f32 z;
};

void fn_710072a110(UnkIter<UnkObj_710072a110*>, UnkIter<UnkObj_710072a110*>, UnkNearer_710072a110&);

void fn_71007294d4(UnkBillboardComponent_l7294d4* self, const UnkPoint_l7294d4* point,
                   base::global::CRntVector<UnkObj_710072a110*>* out) {
    out->count = 0;
    for (s32 i = 0; i < self->item_count; i++) {
        UnkBillboardItem_l7294d4* item = &self->items[i];
        if (item->active)
            out->PushBack(reinterpret_cast<UnkObj_710072a110*>(item));
    }
    UnkNearer_710072a110 nearer = {point->x, point->y, point->z};
    fn_710072a110({out->data}, {out->data + out->count}, nearer);
}
