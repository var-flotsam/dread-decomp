// CCollider's unit (2503): inserts a copy of an array of 8-byte elements at an index of an array of them,
// moving the later ones up one place (growing the outer array first when it is full); appending is
// fn_7100d43e70.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkPtrArray_ovb0034.h"
#include "game/UnkPtrArrays_ovb0034.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

static_assert(sizeof(UnkPtrArray_ovb0034) == 0x28, "UnkPtrArray_ovb0034 layout");

// Builds `dst` as a copy of `src`: its settings, the capacity reserved, then the pointers.
static inline void CopyConstruct(UnkPtrArray_ovb0034* dst, const UnkPtrArray_ovb0034* src) {
    dst->data = nullptr;
    dst->count = 0;
    dst->capacity = 0;
    dst->step = src->step;
    dst->field_0x14 = src->field_0x14;
    dst->flags = src->flags;
    dst->allocator = src->allocator;
    u32 n = src->capacity;
    if (n != 0) {
        // The array's reserve, written out: an existing array would be moved over and freed.
        void** p = static_cast<void**>(dst->allocator->Allocate((u64)n * 8, 8, dst->flags));
        if (dst->data) {
            __builtin_memcpy(p, dst->data, (u64)dst->count * 8);
            dst->allocator->Free(dst->data);
        }
        dst->data = p;
        dst->capacity = n;
    }
    __builtin_memcpy(dst->data, src->data, (u64)src->count * 8);
    dst->count = src->count;
}

void fn_7100d441e0(UnkPtrArrays_ovb0034* self, const UnkPtrArray_ovb0034* value, u32 index) {
    using E = UnkPtrArray_ovb0034;
    u32 n = self->count;
    if (n == index) {
        fn_7100d43e70(self, value);
        return;
    }
    u32 cap = self->capacity;
    if (cap <= n && self->step != 0) {
        u32 grown = (n / self->step + 1) * self->step;
        if (cap < grown) {
            E* p = static_cast<E*>(self->allocator->Allocate((u64)grown * sizeof(E), 8, self->flags));
            if (E* s = self->data) {
                E* o = p;
                for (u32 i = 0; i < self->count; ++i, ++s, ++o) {
                    new (o) E(static_cast<E&&>(*s));
                    s->~E();
                }
                self->allocator->Free(self->data);
            }
            self->data = p;
            self->capacity = grown;
        }
    }
    // The arrays from the last down to the index move up one place (the index runs through -1 when it is 0).
    for (u32 i = self->count - 1; i >= index; --i) {
        E* q = &self->data[i];
        new (q + 1) E(static_cast<E&&>(*q));
        self->data[i].~E();
        if (i == 0)
            break;
    }
    CopyConstruct(&self->data[index], value);
    ++self->count;
}
