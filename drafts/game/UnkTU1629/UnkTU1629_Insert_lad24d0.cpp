// Unit 1629: inserts a copy of a 0x80-byte object into an array of them at an index, moving the later ones
// up one place (growing the array first when it is full): CRntVector::Insert written out.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU1629.h"
#include "types.h"

void fn_7100acfb14(void*, const void*);

struct UnkObject_lad24d0 {
    u64 unk_0x0[0x10];

    UnkObject_lad24d0(UnkObject_lad24d0&& other) { fn_7100acf988(this, &other); }
    UnkObject_lad24d0(const UnkObject_lad24d0& other) { fn_7100acfb14(this, &other); }
};
static_assert(sizeof(UnkObject_lad24d0) == 0x80, "UnkObject_lad24d0 layout");

using UnkObjects_lad24d0 = base::global::CRntVector<UnkObject_lad24d0>;

static inline void Destroy(UnkObject_lad24d0* object) {
    fn_7100ad04c4(object);
}

// Allocates new_capacity objects and moves the objects over, freeing the old array.
static inline UnkObject_lad24d0* MoveTo(UnkObjects_lad24d0* v, u32 new_capacity) {
    UnkObject_lad24d0* p = static_cast<UnkObject_lad24d0*>(
        v->allocator->Allocate((u64)new_capacity * sizeof(UnkObject_lad24d0), 8, v->flags));
    if (UnkObject_lad24d0* src = v->data) {
        UnkObject_lad24d0* dst = p;
        for (u32 i = 0; i < v->count; ++i) {
            new (dst) UnkObject_lad24d0(static_cast<UnkObject_lad24d0&&>(*src));
            Destroy(src);
            ++dst;
            ++src;
        }
        v->allocator->Free(v->data);
    }
    return p;
}

void fn_7100ad24d0(UnkObjects_lad24d0* self, const UnkObject_lad24d0* value, u32 index) {
    u32 cap = self->capacity;
    u32 n = self->count;
    UnkObject_lad24d0* slot;
    if (n == index) {
        u32 new_capacity = cap;
        if (cap <= n && self->step != 0)
            new_capacity = (index / self->step + 1) * self->step;
        if ((s32)new_capacity <= (s32)index)
            for (;;) {
            }
        if (cap < new_capacity) {
            UnkObject_lad24d0* p = MoveTo(self, new_capacity);
            index = self->count;
            self->data = p;
            self->capacity = new_capacity;
        }
        slot = &self->data[index];
    } else {
        if (cap <= n && self->step != 0) {
            u32 grown = (n / self->step + 1) * self->step;
            if (cap < grown) {
                UnkObject_lad24d0* q = MoveTo(self, grown);
                n = self->count;
                self->data = q;
                self->capacity = grown;
            }
        }
        for (u32 i = n - 1; i >= index; --i) {
            UnkObject_lad24d0* q = &self->data[i];
            new (q + 1) UnkObject_lad24d0(static_cast<UnkObject_lad24d0&&>(*q));
            Destroy(&self->data[i]);
            if (i == 0)
                break;
        }
        slot = &self->data[index];
    }
    new (slot) UnkObject_lad24d0(*value);
    ++self->count;
}
