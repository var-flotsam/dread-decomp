// CBreakableTileGroupComponent unit (unit 1167): a reflected flat map's "set by key" move slot (CCollectionType
// +0x148; src/reflection_types/collection_types_00.cpp). Keys are 8-byte words, values 0x28-byte growable arrays:
// the entry is found by key and, unless it is the given array itself, emptied and the given array moved in (the
// shape of src/game/CActor/UnkReflMapMoveSet_b44.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkTileElem_A5_b71 {
    u64 a;
    u64 b;
};
using UnkTileVector_A5_b71 = base::global::CRntVector<UnkTileElem_A5_b71>;

struct UnkTileFlatMap_A5_b71;
struct UnkTileArray_A5_b71;
void fn_710076037c(UnkTileFlatMap_A5_b71* self, const u64* key, UnkTileArray_A5_b71* value) {
    auto* map = reinterpret_cast<base::global::CRntSmallDictionary<u64, UnkTileVector_A5_b71>*>(self);
    UnkTileVector_A5_b71* dst = map->Find(*key);
    UnkTileVector_A5_b71* from = reinterpret_cast<UnkTileVector_A5_b71*>(value);
    if (dst != map->End() && dst != from)
        *dst = static_cast<UnkTileVector_A5_b71&&>(*from);
}

// The copy slot (+0x140) of the same map, over the engine array of 16-byte elements: the entry's elements are
// dropped, its array grown to the given array's capacity when smaller, and the elements copied in.
static inline void CopyFrom_A5_b71(UnkTileVector_A5_b71* self,
                                   const UnkTileVector_A5_b71* o) {
    if (self == o)
        return;
    self->Clear();
    self->Reserve(o->capacity);
    __builtin_memcpy(self->data, o->data, (u64)o->count * sizeof(UnkTileElem_A5_b71));
    self->count = o->count;
}

struct UnkTileVecFlatMap_A5_b71;
void fn_7100760260(UnkTileVecFlatMap_A5_b71* self, const u64* key, const UnkTileVector_A5_b71* value) {
    auto* map = reinterpret_cast<base::global::CRntSmallDictionary<u64, UnkTileVector_A5_b71>*>(self);
    UnkTileVector_A5_b71* dst = map->Find(*key);
    if (dst != map->End())
        CopyFrom_A5_b71(dst, value);
}
