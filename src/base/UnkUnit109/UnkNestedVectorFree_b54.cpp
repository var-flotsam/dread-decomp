// Units 108 and 109 of tools/tu_map.py: three identical frees of a base::global::CRntVector of 0x48-byte
// records, each record starting with a vector of its own that is freed first (the records' other
// fields need no destruction). One instantiation per record type.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU109.h"
#include "types.h"

template <int Tag>
struct UnkVectorRecord48_b54a1 {
    base::global::CRntVector<u8> items;
    u8 field_0x28[0x20];
};

template <int Tag>
static inline void FreeVector_b54a1(base::global::CRntVector<UnkVectorRecord48_b54a1<Tag>>* self) {
    if (self->data) {
        for (u64 i = 0; i < self->count; ++i)
            self->data[i].items.Free();
        self->count = 0;
        self->allocator->Free(self->data);
        self->capacity = 0;
    }
}

void fn_710011ef20(base::global::CRntVector<UnkVectorRecord48_b54a1<0>>* self) { FreeVector_b54a1(self); }
void fn_7100123fb0(base::global::CRntVector<UnkVectorRecord48_b54a1<1>>* self) { FreeVector_b54a1(self); }
void fn_71001254a4(base::global::CRntVector<UnkVectorRecord48_b54a1<2>>* self) { FreeVector_b54a1(self); }
