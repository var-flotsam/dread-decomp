// CMinimapData's unit: a reflected flat map's "set by key" move slot (CCollectionType +0x148;
// src/reflection_types/collection_types_00.cpp) with 8-byte keys and engine arrays (base::global::CRntVector) of string
// ids as values, moved in by the array's move assignment. The ids are released in two steps (as CStrId::Reset).
// The b72 shape (src/game/CNavMeshItemComponent/UnkReflFlatMapSet_A4_b72.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using UnkIdVector_A6_b76 = base::global::CRntVector<base::global::CStrId>;

struct UnkIdVectorFlatMap_A6_b76 {
    UnkIdVector_A6_b76* values;
    u64* keys;
    u32 count;

    UnkIdVector_A6_b76* End() { return &values[count]; }
    UnkIdVector_A6_b76* Find(const u64* key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == *key)
                return values + i;
        return values + count;
    }
};

void fn_7100e5d56c(UnkIdVectorFlatMap_A6_b76* self, const u64* key, UnkIdVector_A6_b76* value) {
    UnkIdVector_A6_b76* dst = self->Find(key);
    if (dst != self->End())
        *dst = static_cast<UnkIdVector_A6_b76&&>(*value);
}
