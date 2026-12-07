// Unit 108: inserts a copy of a 12-byte value into a growable array of them at the given index
// (CRntVector<T>::Insert written out), shifting the later ones up. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkXformNode.h"
#include "types.h"

using UnkValues_l1228ec = base::global::CRntVector<base::math::CVector3D>;

// Allocates new_capacity values and copies the values over, freeing the old array.
static inline base::math::CVector3D* MoveTo(UnkValues_l1228ec* v, u32 new_capacity) {
    base::math::CVector3D* p = static_cast<base::math::CVector3D*>(v->allocator->Allocate((u64)new_capacity * sizeof(base::math::CVector3D), 8, v->flags));
    if (v->data) {
        base::math::CVector3D* src = v->data;
        base::math::CVector3D* dst = p;
        for (u32 i = 0; i < v->count; ++i, ++dst, ++src)
            new (dst) base::math::CVector3D(*src);
        v->allocator->Free(v->data);
    }
    return p;
}

void fn_71001228ec(UnkValues_l1228ec* self, const base::math::CVector3D* value, u32 index) {
    u32 cap = self->capacity;
    u32 n = self->count;
    if (n == index) {
        base::math::CVector3D* p;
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
        new (&p[index]) base::math::CVector3D(*value);
    } else {
        if (cap <= n && self->step != 0) {
            u32 grown = self->GrownCapacity(n);
            if (cap < grown) {
                base::math::CVector3D* q = MoveTo(self, grown);
                self->data = q;
                self->capacity = grown;
                n = self->count;
            }
        }
        for (u32 i = n - 1; i >= index; --i) {
            base::math::CVector3D* q = &self->data[i];
            new (q + 1) base::math::CVector3D(*q);
            if (i == 0)
                break;
        }
        new (&self->data[index]) base::math::CVector3D(*value);
    }
    ++self->count;
}
