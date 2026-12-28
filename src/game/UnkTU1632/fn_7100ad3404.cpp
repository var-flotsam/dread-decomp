// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"

// A value being copied: its type is set only when the type has a copy constructor.
struct UnkTmpValue_b0217 {
    void* storage;
    const base::reflection::CType* type;
    UnkTmpValue_b0217() : type(nullptr) {}
    ~UnkTmpValue_b0217() {
        if (type) {
            type->m_destroy(this);
            type = nullptr;
        }
    }
};

void ConstructErasedValueVectorFromArray(ErasedValueVector* self, const ErasedValue* values, u64 count) {
    u32 n = count;
    self->step = 10;
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->grow_on_access = true;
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
        const base::reflection::CType* type = it->type;
        if (type->m_copyConstruct) {
            tmp.type = type;
            type->m_copyConstruct(&tmp, it);
        }
        fn_710023b424(self, reinterpret_cast<const ErasedValue*>(&tmp));
    }
}
