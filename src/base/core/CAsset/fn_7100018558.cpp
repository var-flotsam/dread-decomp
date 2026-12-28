// Copies of fn_7100e59f50 (src/game/logic/collision/CCollider/fn_7100d3d424.cpp) for other record types, naming their own callees and data
// (the comments are adapted from the original's): fn_7100018558, fn_710025ff90. Copy-assignments of maps of ids to
// records (values at 0, keys at 8, sharing one count): both sides are destroyed, the storage is reallocated when the
// other's count differs from the capacity, then the values are assigned and the keys copied, counting a use of each.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/AssetPathTable.h"
#include "base/core/AssetTypePaths.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

using namespace base::global;

template <class Map, void (*Destroy)(typename Map::value_type*), void (*Free)(Map*), void (*Allocate)(Map*, u32),
          void (*AssignValue)(typename Map::value_type*, const typename Map::value_type*)>
static inline Map* Assign(Map* self, const Map* other) {
    using K = typename Map::key_type;
    if (self != other) {
        if (self->keys)
            for (u64 i = 0; i < self->count; ++i)
                self->keys[i].~K();
        if (self->values)
            for (u32 i = 0; i < self->count; ++i)
                Destroy(&self->values[i]);
        self->count = 0;
        if (other->count != self->capacity) {
            Free(self);
            Allocate(self, other->count);
        }
        self->count = other->count;
        for (u32 i = 0; i < self->count; ++i)
            AssignValue(&self->values[i], &other->values[i]);
        self->count = other->count;
        for (u32 i = 0; i < self->count; ++i) {
            StringPoolEntry* data = other->keys[i].data;
            __builtin_memcpy(&self->keys[i], &data, sizeof(data));
            if (&g_string_pool->empty != data)
                ++data->ref_count;
        }
    }
    return self;
}

using base::core::AssetTypePaths;

CRntSmallDictionary<CStrId, AssetTypePaths>* fn_7100018558(CRntSmallDictionary<CStrId, AssetTypePaths>* self,
                                                           const CRntSmallDictionary<CStrId, AssetTypePaths>* other) {
    return Assign<CRntSmallDictionary<CStrId, AssetTypePaths>, fn_7100017ce8, fn_710001871c, fn_7100017948,
                  fn_7100017ba0>(self, other);
}

// Ids to 0x60-byte objects destroyed through their vtable.
struct UnkVirtualRecord60 {
    virtual ~UnkVirtualRecord60();
    u64 unk_0x8[0x58 / 8];
};
inline void DestroyVirtual(UnkVirtualRecord60* record) {
    record->~UnkVirtualRecord60();
}
using UnkIdVirtualRecordMap = CRntSmallDictionary<UnkStrIdTwoStep, UnkVirtualRecord60>;
void fn_7100260164(UnkIdVirtualRecordMap* self);                // frees the storage
void fn_710025fdf4(UnkIdVirtualRecordMap* self, u32 capacity);  // Reserve
void fn_710025f17c(UnkVirtualRecord60* self, const UnkVirtualRecord60* other);

UnkIdVirtualRecordMap* fn_710025ff90(UnkIdVirtualRecordMap* self, const UnkIdVirtualRecordMap* other) {
    return Assign<UnkIdVirtualRecordMap, DestroyVirtual, fn_7100260164, fn_710025fdf4, fn_710025f17c>(self, other);
}
