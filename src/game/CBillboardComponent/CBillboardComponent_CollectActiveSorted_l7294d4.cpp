// CBillboardComponent: collects the active items (0x148-byte entries at +0x50) into a vector and sorts
// them by distance from a point (fn_710072a110).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "../../game_s7/UnkIter.h"
#include "base/math/CVector.h"
#include "game/CBillboardComponent.h"
#include "types.h"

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

void fn_710072a110(UnkIter<UnkObj_710072a110*>, UnkIter<UnkObj_710072a110*>, UnkNearer_710072a110&);

// The sort takes the comparison by reference; the iterators are read before the comparison is built.
static inline void Sort(UnkIter<UnkObj_710072a110*> first, UnkIter<UnkObj_710072a110*> last,
                        UnkNearer_710072a110&& nearer) {
    fn_710072a110(first, last, nearer);
}

struct UnkPoint_l7294d4;

void fn_71007294d4(UnkBillboardComponent_l7294d4* self, const UnkPoint_l7294d4* from,
                   base::global::CRntVector<UnkObj_710072a110*>* out) {
    const base::math::CVector3D* point = reinterpret_cast<const base::math::CVector3D*>(from);
    out->count = 0;
    for (s32 i = 0; i < self->item_count; i++) {
        UnkBillboardItem_l7294d4* item = &self->items[i];
        if (item->active)
            out->PushBack(reinterpret_cast<UnkObj_710072a110*>(item));
    }
    Sort({out->begin()}, {out->end()}, {point->x, point->y, point->z});
}
