// CFlockingSwarmControllerComponent unit: resizes an array of 12-byte records to `n` entries: it grows
// to exactly `n` (the records copied word by word) and the new records are zeroed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "types.h"

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100738164(base::global::CRntVector<UnkRec12_l738164>* self, u32 n) {
    u32 old = self->count;
    if (old < n) {
        if (self->capacity < n) {
            UnkRec12_l738164* p = static_cast<UnkRec12_l738164*>(
                self->allocator->Allocate((u64)n * sizeof(UnkRec12_l738164), 8, self->flags));
            if (UnkRec12_l738164* src = self->data) {
                UnkRec12_l738164* dst = p;
                for (u32 i = 0; i < self->count; ++i) {
                    dst->field_0x0 = src->field_0x0;
                    dst->field_0x4 = src->field_0x4;
                    dst->field_0x8 = src->field_0x8;
                    ++src;
                    ++dst;
                }
                self->allocator->Free(self->data);
            }
            old = self->count;
            self->data = p;
            self->capacity = n;
        }
        for (u32 i = old; i < n; ++i) {
            UnkRec12_l738164* r = &self->data[i];
            r->field_0x0 = 0;
            r->field_0x4 = 0;
            r->field_0x8 = 0;
        }
        self->count = n;
    } else if (old > n) {
        self->count = n;
    }
}
