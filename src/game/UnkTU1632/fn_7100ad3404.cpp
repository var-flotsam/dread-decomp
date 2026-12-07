#include <new>

#include "base/ErasedValueVector.h"

// A value being copied: its function table is set only when the copy hook exists.
struct UnkTmpValue_b0217 {
    void* storage;
    ErasedValueOps* ops;
    UnkTmpValue_b0217() : ops(nullptr) {}
    ~UnkTmpValue_b0217() {
        if (ops) {
            ops->destroy(reinterpret_cast<ErasedValue*>(this));
            ops = nullptr;
        }
    }
};

void ConstructErasedValueVectorFromArray(ErasedValueVector* self, const ErasedValue* values, u64 count) {
    u32 n = count;
    self->step = 10;
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->field_0x14 = true;
    self->flags = 0xf;
    self->allocator = GetDefaultAllocator();
    if (self->capacity < n) {
        auto* p = static_cast<ErasedValue*>(
            self->allocator->Allocate((u64)n * sizeof(ErasedValue), 8, self->flags));
        if (self->data) {
            ErasedValue* src = self->data;
            ErasedValue* dst = p;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                new (dst) ErasedValue(static_cast<ErasedValue&&>(*src));
                src->~ErasedValue();
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = n;
    }
    for (const ErasedValue* it = values, *end = it + count; it != end; ++it) {
        UnkTmpValue_b0217 tmp;
        ErasedValueOps* ops = it->ops;
        if (ops->copy) {
            tmp.ops = ops;
            ops->copy(reinterpret_cast<ErasedValue*>(&tmp), it);
        }
        fn_710023b424(self, reinterpret_cast<const ErasedValue*>(&tmp));
    }
}
