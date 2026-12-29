// Unit 341 (CActor): the owned-object slot at an index of an array, growing the array up to it with
// empty slots: CRntVector::GrowAt written out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkOwnedObject_l243c24.h"
#include "types.h"

// An owning pointer to an UnkOwnedObject_l243c24.
struct UnkOwnedSlot_l243ec4 {
    UnkOwnedObject_l243c24* ptr;

    UnkOwnedSlot_l243ec4() : ptr(nullptr) {}
    UnkOwnedSlot_l243ec4(UnkOwnedSlot_l243ec4&& o) {
        UnkOwnedObject_l243c24* moved = o.ptr;
        o.ptr = nullptr;
        ptr = moved;
    }
    ~UnkOwnedSlot_l243ec4() {
        UnkOwnedObject_l243c24* old = ptr;
        ptr = nullptr;
        if (old) {
            old->vf_0x90();
            old->vf_0x10();
        }
    }
};

UnkOwnedSlot_l243ec4* fn_7100243ec4(base::global::CRntVector<UnkOwnedSlot_l243ec4>* self, u32 index) {
    if (self->grow_on_access && self->count <= index) {
        // First to the next multiple of the step, then to exactly index + 1 slots.
        u32 cap = self->capacity;
        if (cap <= index && self->step != 0) {
            u32 grown = (index / self->step + 1) * self->step;
            if (cap < grown) {
                self->Reserve(grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            self->Reserve(n);
        for (u32 i = self->count; i < n; ++i)
            new (&self->data[i]) UnkOwnedSlot_l243ec4();
        self->count = n;
    }
    return &self->data[index];
}
