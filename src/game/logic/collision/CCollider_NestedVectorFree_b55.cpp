// Unit 2503 (game::logic::collision::CCollider, tools/tu_map.py): a copy of fn_71001254a4
// (src/base/UnkUnit109/UnkNestedVectorFree_b54.cpp), the free of a base::global::CRntVector of 0x28-byte
// records, each a vector of its own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkVectorRecord28_b55 {
    base::global::CRntVector<u8> items;
};

void fn_7100d43b98(base::global::CRntVector<UnkVectorRecord28_b55>* self) {
    if (self->data) {
        for (u64 i = 0; i < self->count; ++i)
            self->data[i].items.Free();
        self->count = 0;
        self->allocator->Free(self->data);
        self->capacity = 0;
    }
}
