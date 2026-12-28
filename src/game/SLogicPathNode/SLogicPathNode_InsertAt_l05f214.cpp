// SLogicPathNode unit: inserts a copy of a 0x50-byte item at an index of an item array, moving the later
// ones up one place (growing the array first when it is full); inserting at the end appends through
// fn_71004dccac.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

using base::global::CRntVector;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710105f214(CRntVector<UnkItem>* self, const UnkItem* value, u32 index) {
    using E = UnkItem;
    u32 n = self->count;
    if (n == index) {
        fn_71004dccac(self, value);
        return;
    }
    u32 cap = self->capacity;
    if (cap <= n && self->step != 0)
        cap = (n / self->step + 1) * self->step;
    self->Reserve(cap);
    // The items from the last down to the index move up one place (the index runs through -1 when it is 0).
    for (u32 i = self->count - 1; i >= index; --i) {
        E* q = &self->data[i];
        new (q + 1) E(static_cast<E&&>(*q));
        self->data[i].~E();
        if (i == 0)
            break;
    }
    new (&self->data[index]) E(*value);
    ++self->count;
}
