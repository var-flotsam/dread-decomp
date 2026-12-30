// CNavMeshItemComponent unit: a reflected flat map's "set by key" slots (CCollectionType +0x148 move, +0x140
// copy; src/reflection_types/collection_types_00.cpp), copies of the CBreakableTileGroupComponent pair
// (src/game/CBreakableTileGroupComponent/UnkReflFlatMapMoveSet_A5_b71.cpp) with 8-byte elements in the copied
// arrays. Keys are 8-byte words, values 0x28-byte growable arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkTileElem_A4_b72 {
    u64 a;
};
using UnkTileVector_A4_b72 = base::global::CRntVector<UnkTileElem_A4_b72>;

struct UnkTileFlatMap_A4_b72;
struct UnkTileArray_A4_b72;
void fn_71009c3c94(UnkTileFlatMap_A4_b72* self, const u64* key, UnkTileArray_A4_b72* value) {
    auto* map = reinterpret_cast<base::global::CRntSmallDictionary<u64, UnkTileVector_A4_b72>*>(self);
    UnkTileVector_A4_b72* dst = map->Find(*key);
    UnkTileVector_A4_b72* from = reinterpret_cast<UnkTileVector_A4_b72*>(value);
    if (dst != map->End() && dst != from)
        *dst = static_cast<UnkTileVector_A4_b72&&>(*from);
}

// The copy slot (+0x140) of the same map, over the engine array of 8-byte elements: the entry's elements are
// dropped, its array grown to the given array's capacity when smaller, and the elements copied in.
static inline void CopyFrom_A4_b72(UnkTileVector_A4_b72* self,
                                   const UnkTileVector_A4_b72* o) {
    if (self == o)
        return;
    self->Clear();
    self->Reserve(o->capacity);
    __builtin_memcpy(self->data, o->data, (u64)o->count * sizeof(UnkTileElem_A4_b72));
    self->count = o->count;
}

struct UnkTileVecFlatMap_A4_b72;
void fn_71009c3b78(UnkTileVecFlatMap_A4_b72* self, const u64* key, const UnkTileVector_A4_b72* value) {
    auto* map = reinterpret_cast<base::global::CRntSmallDictionary<u64, UnkTileVector_A4_b72>*>(self);
    UnkTileVector_A4_b72* dst = map->Find(*key);
    if (dst != map->End())
        CopyFrom_A4_b72(dst, value);
}
