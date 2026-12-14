// UnkTU1632: appends a type-erased value to a growable array of them, growing it to the next
// multiple of its step first. Names and layouts are placeholders.
#include "base/ErasedValueVector.h"

void fn_7100ad386c(base::global::CRntVector<ErasedValue>* self, ErasedValue* value) {
    u32 n = self->count;
    u32 old_capacity = self->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && self->step != 0)
        new_capacity = (n / self->step + 1) * self->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    self->Reserve(new_capacity);
    n = self->count;
    ErasedValue* data = self->data;
    const base::reflection::CType* type = value->type;
    data[n].type = type;
    if (type && type->m_moveConstruct)
        type->m_moveConstruct(&data[(u64)n], value);
    value->type = nullptr;
    ++self->count;
}
