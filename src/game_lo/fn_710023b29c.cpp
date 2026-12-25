// Copy-assigns an engine array of 16-byte type-erased values: destroys the current elements,
// grows the buffer to the other array's count if needed, then appends a copy of each element.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"

ErasedValueVector* fn_710023b29c(ErasedValueVector* self, const ErasedValueVector* other) {
    if (self != other) {
        for (u32 i = 0; i < self->count; ++i)
            self->data[i].~ErasedValue();
        self->count = 0;

        u32 n = other->capacity;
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

        for (const ErasedValue* it = other->data, *end = it + other->count; it != end; ++it)
            fn_710023b424(self, it);
    }
    return self;
}
