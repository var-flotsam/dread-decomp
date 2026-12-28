// Unit 108: inserts a copy of a 12-byte value into a growable array of them at the given index
// (CRntVector<T>::Insert written out), shifting the later ones up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkXformNode.h"
#include "types.h"

using UnkValues_l1228ec = base::global::CRntVector<base::math::Vector3>;

// Allocates new_capacity values and copies the values over, freeing the old array.
static inline base::math::Vector3* MoveTo(UnkValues_l1228ec* v, u32 new_capacity) {
    base::math::Vector3* p = static_cast<base::math::Vector3*>(v->allocator->Allocate((u64)new_capacity * sizeof(base::math::Vector3), 8, v->flags));
    if (v->data) {
        base::math::Vector3* src = v->data;
        base::math::Vector3* dst = p;
        for (u32 i = 0; i < v->count; ++i, ++dst, ++src)
            new (dst) base::math::Vector3(*src);
        v->allocator->Free(v->data);
    }
    return p;
}

void fn_71001228ec(UnkValues_l1228ec* self, const base::math::Vector3* value, u32 index) {
    u32 cap = self->capacity;
    u32 n = self->count;
    if (n == index) {
        base::math::Vector3* p;
        u32 new_capacity = cap;
        if (cap <= n && self->step != 0)
            new_capacity = self->GrownCapacity(index);
        if ((s32)new_capacity <= (s32)index)
            for (;;) {
            }
        if (cap < new_capacity) {
            p = MoveTo(self, new_capacity);
            index = self->count;
            self->data = p;
            self->capacity = new_capacity;
        } else {
            p = self->data;
        }
        new (&p[index]) base::math::Vector3(*value);
    } else {
        if (cap <= n && self->step != 0) {
            u32 grown = self->GrownCapacity(n);
            if (cap < grown) {
                base::math::Vector3* q = MoveTo(self, grown);
                self->data = q;
                self->capacity = grown;
                n = self->count;
            }
        }
        for (u32 i = n - 1; i >= index; --i) {
            base::math::Vector3* q = &self->data[i];
            new (q + 1) base::math::Vector3(*q);
            if (i == 0)
                break;
        }
        new (&self->data[index]) base::math::Vector3(*value);
    }
    ++self->count;
}
