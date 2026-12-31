// CCentralUnitComponent unit: erase the 0x80-byte entry an index iterator names from a base::global::CRntVector,
// moving each later entry down one and destroying the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkEntry_cu.h"
#include "game/UnkArray_untyped.h"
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

// The index is taken again from the element's address and the array's, held without a type.
void fn_710077a1b0(base::global::CRntVector<UnkEntry_cu>* self, const u32* it) {
    const u8* begin = static_cast<const u8*>(reinterpret_cast<const UnkArray*>(self)->data);
    const UnkEntry_cu* element = reinterpret_cast<const UnkEntry_cu*>(begin) + *it;
    EraseAt_l77a1b0(self, static_cast<u32>((reinterpret_cast<const u8*>(element) - begin) / sizeof(UnkEntry_cu)));
}
