// Unit 2702 (CAIComponent's neighbourhood): stores a callback-set element at an index of the
// callback-set array, growing the array first (value-initialised new elements) when the index is
// past the end and growing is allowed; the element is moved in. Names and layouts are placeholders.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "game/UnkCallbackSetVector.h"
#include "types.h"

static inline void Grow_l113f5c(UnkCallbackSetVector* self, u32 index) {
    u32 capacity = self->capacity;
    if (capacity <= index && self->step != 0)
        capacity = (index / self->step + 1) * self->step;
    fn_71011143d8(self, capacity);
    u32 n = index + 1;
    fn_71011143d8(self, n);
    u32 i = self->count;
    if (i < n) {
        do {
            new (&self->data[i]) UnkCallbackSetElem();
        } while (++i < n);
    }
    self->count = n;
}

// The element's move assignment: shares the owner, copies the callbacks and empties the source,
// then copies the word.
static inline void MoveAssign_l113f5c(UnkCallbackSetElem& dst, UnkCallbackSetElem& src) {
    fn_7100234f78(reinterpret_cast<base::CountedRef*>(&dst.set.owner),
                  reinterpret_cast<const base::CountedRef*>(&src.set.owner));
    ErasedValueVector* list = &src.set.callbacks;
    dst.set.field_0x30 = src.set.field_0x30;
    fn_710023b29c(&dst.set.callbacks, list);
    src.set.field_0x30 = 0;
    fn_7100ad3588(list);
    if (UnkRefCounted* p = src.set.owner) {
        if (--p->ref_count == 0)
            p->Delete();
        src.set.owner = nullptr;
    }
    dst.field_0x40 = src.field_0x40;
}

void fn_7101113f5c(UnkCallbackSetVector* self, const u32* index, UnkCallbackSetElem* value) {
    u32 i = *index;
    if (self->field_0x14 && self->count <= i)
        Grow_l113f5c(self, i);
    MoveAssign_l113f5c(self->data[i], *value);
}
