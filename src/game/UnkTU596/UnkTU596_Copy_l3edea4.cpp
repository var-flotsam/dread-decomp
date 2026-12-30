// Unit 596: copy-constructs an array of 12-byte records: CRntVector's copy constructor written out
// (take the source's settings and allocator, reserve its capacity, then append each record).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkElement_71003ee090.h"
#include "types.h"

struct UnkKeyValue_l3edea4;
using UnkKeyValueVector_l3edea4 = base::global::CRntVector<UnkKeyValue_l3edea4>;

void fn_71003edea4(UnkKeyValueVector_l3edea4* self_, const UnkKeyValueVector_l3edea4* other_) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkElement_71003ee090>*>(self_);
    auto* other = reinterpret_cast<const base::global::CRntVector<UnkElement_71003ee090>*>(other_);
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other->step;
    self->grow_on_access = other->grow_on_access;
    self->flags = other->flags;
    self->allocator = other->allocator;
    self->Reserve(other->capacity);
    for (const UnkElement_71003ee090 *it = other->data, *end = it + other->count; it != end; ++it) {
        // Append, growing to the next multiple of the step when full.
        u32 n = self->count;
        u32 cap = self->capacity;
        u32 new_capacity = cap;
        if (cap <= n && self->step != 0)
            new_capacity = (n / self->step + 1) * self->step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        if (cap < new_capacity) {
            self->Reserve(new_capacity);
            n = self->count;
        }
        new (&self->data[n]) UnkElement_71003ee090(*it);
        ++self->count;
    }
}
