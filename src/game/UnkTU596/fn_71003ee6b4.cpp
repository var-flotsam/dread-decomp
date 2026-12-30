// Unit 596: the element at an index of an array of 12-byte records, growing the array up to it with
// default records (zero, zero and -1): CRntVector::GrowAt written out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkElement_71003ee090.h"
#include "types.h"

struct UnkKeyValue_l3ee6b4;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkElement_71003ee090* fn_71003ee6b4(base::global::CRntVector<UnkKeyValue_l3ee6b4>* self_, u32 index) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkElement_71003ee090>*>(self_);
    if (self->grow_on_access && self->count <= index) {
        // First to the next multiple of the step, then to exactly index + 1 records.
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
            self->data[i] = UnkElement_71003ee090();
        self->count = n;
    }
    return &self->data[index];
}
