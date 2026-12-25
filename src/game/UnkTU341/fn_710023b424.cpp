// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "types.h"

// Appends a copy of `value`: the array grows first (its elements moved over), and the copy is
// made by the value's own copy function, when it has one.
// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
void fn_710023b424(ErasedValueVector* self, const ErasedValue* value) {
    u32 n = self->count;
    u32 capacity = self->capacity;
    u32 new_capacity = capacity;
    if (capacity <= n && self->step != 0)
        new_capacity = (n / self->step + 1) * self->step;
    if ((s32)n >= (s32)new_capacity)  // hangs, as base::global::CRntVector::PushBack does
        for (;;) {
        }
    ErasedValue* p;
    if (capacity < new_capacity) {
        p = static_cast<ErasedValue*>(
            self->allocator->Allocate((u64)new_capacity * sizeof(ErasedValue), 8, self->flags));
        if (ErasedValue* src = self->data) {
            ErasedValue* dst = p;
            for (u32 i = 0; i < self->count; ++i) {
                new (dst) ErasedValue(static_cast<ErasedValue&&>(*src));
                ++dst;
                ++src;
            }
            self->allocator->Free(self->data);
        }
        n = self->count;
        self->data = p;
        self->capacity = new_capacity;
    } else {
        p = self->data;
    }
    p[n].type = nullptr;
    const base::reflection::CType* type = value->type;
    if (type->m_copyConstruct) {
        p[n].type = type;
        type->m_copyConstruct(&p[n], value);
    }
    ++self->count;
}
