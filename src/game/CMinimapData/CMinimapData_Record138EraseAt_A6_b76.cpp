// CMinimapData's unit: reflected collection erase (slot 0x128) for a base::global::CRntVector of 0x138-byte records with
// an out-of-line destructor (fn_7100e4e310) and move constructor (fn_7100e51078): the record an index iterator
// names is destroyed, each later one moved down one and the moved-from one destroyed. The index goes through a
// byte offset from the vector itself (build/b67/b67a6.md).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CMinimapData.h"
#include "game/UnkTU2563.h"
#include "types.h"

// A moving magnet surface (include/game/CMinimapData.h).
using UnkRecord138_A6_b76 = CMinimapData::SMovingMagnetSurfaceData;

static inline void EraseAt_A6_b76(base::global::CRntVector<UnkRecord138_A6_b76>* self,
                                  u32 index) {
    if (index >= self->count)
        return;
    self->data[index].~UnkRecord138_A6_b76();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkRecord138_A6_b76* src = &self->data[i] + 1;
        new (src - 1) UnkRecord138_A6_b76(static_cast<UnkRecord138_A6_b76&&>(*src));
        (&self->data[i] + 1)->~UnkRecord138_A6_b76();
    }
    self->count = self->count - 1;
}

void fn_7100e61f8c(base::global::CRntVector<UnkRecord138_A6_b76>* self, const u32* it) {
    UnkRecord138_A6_b76* base = reinterpret_cast<UnkRecord138_A6_b76*>(self);
    u64 offset = (u64)*it * sizeof(UnkRecord138_A6_b76);
    UnkRecord138_A6_b76* p = reinterpret_cast<UnkRecord138_A6_b76*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_A6_b76(self, (u32)(p - base));
}
