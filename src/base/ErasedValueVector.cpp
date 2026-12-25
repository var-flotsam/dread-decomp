// The type-erased array's clear (base/ErasedValueVector.h), in unit 1632 of tools/tu_map.py: destroys
// each value that holds one and empties the array, keeping its buffer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"

void fn_7100ad3588(ErasedValueVector* self) {
    for (u64 i = 0; i < self->count; ++i) {
        ErasedValue& v = self->data[i];
        if (v.type) {
            v.type->m_destroy(&v);
            v.type = nullptr;
        }
    }
    self->count = 0;
}
