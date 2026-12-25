// Copy of fn_7101131d60 (src/game/CSpawnPointComponent/CSpawnPointComponent_b42.cpp) in the CActor
// unit: the copy assignment of a base::global::CRntVector of 0x40-byte entries beside fn_7100246a94
// (CActor_VectorCopy_b41.cpp): destroy the entries, reserve the other's capacity (entries moved with
// fn_71002458a4), then append a copy of each entry (fn_7100246ba8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkEntry_b41a1.h"
#include "game/UnkTU341.h"
#include "types.h"

// The move constructor and the entry, typed as CActor_VectorCopy_b41.cpp types them (one declaration
// per symbol).

base::global::CRntVector<UnkEntry_b41a1>* fn_7100246d70(base::global::CRntVector<UnkEntry_b41a1>* self,
                                            const base::global::CRntVector<UnkEntry_b41a1>* other) {
    if (self == other)
        return self;
    for (u64 i = 0; i < self->count; ++i)
        self->data[i].~UnkEntry_b41a1();
    self->count = 0;
    u32 n = other->capacity;
    if (self->capacity < n) {
        UnkEntry_b41a1* p = static_cast<UnkEntry_b41a1*>(self->allocator->Allocate((u64)n * sizeof(UnkEntry_b41a1), 8, self->flags));
        if (UnkEntry_b41a1* src_data = self->data) {
            UnkEntry_b41a1* d = p;
            for (u32 i = 0; i < self->count; ++i) {
                new (d) UnkHalf_cu(static_cast<UnkHalf_cu&&>(*reinterpret_cast<UnkHalf_cu*>(src_data)));
                (src_data++)->~UnkEntry_b41a1();
                ++d;
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = n;
    }
    for (const UnkEntry_b41a1 *it = other->data, *end = other->data + other->count; it != end; ++it)
        fn_7100246ba8(self, it);
    return self;
}
