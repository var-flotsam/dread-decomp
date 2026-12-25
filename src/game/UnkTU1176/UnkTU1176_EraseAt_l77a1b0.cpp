// CCentralUnitComponent unit: erase the 0x80-byte entry an index iterator names from a base::global::CRntVector,
// moving each later entry down one and destroying the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkEntry_cu.h"
#include "types.h"

static inline void EraseAt_l77a1b0(base::global::CRntVector<UnkEntry_cu>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].~UnkEntry_cu();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkEntry_cu* src = &self->data[i] + 1;
        new (src - 1) UnkEntry_cu(static_cast<UnkEntry_cu&&>(*src));
        (&self->data[i] + 1)->~UnkEntry_cu();
    }
    self->count = self->count - 1;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710077a1b0(base::global::CRntVector<UnkEntry_cu>* self, const u32* it) {
    UnkEntry_cu* base = reinterpret_cast<UnkEntry_cu*>(self);
    u64 offset = (u64)*it * sizeof(UnkEntry_cu);
    UnkEntry_cu* p = reinterpret_cast<UnkEntry_cu*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_l77a1b0(self, (u32)(p - base));
}
