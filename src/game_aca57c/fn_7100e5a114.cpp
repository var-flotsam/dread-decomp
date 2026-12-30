// Shrink-to-fit of a container of two parallel arrays (records and their string ids) sharing a
// count and capacity: both are reallocated to the count, the elements moved over (each source
// destroyed) and the old arrays freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkRecord60.h"
#include "game/UnkTU2563.h"
#include "types.h"

using base::global::CStrId;

using UnkRecordTable = base::global::CRntSmallDictionary<CStrId, UnkRecord60>;

// The container's type as its callers (src/game/logic/collision/CCollider/fn_7100d3d424.cpp) declare it.
struct UnkIdRecordMap;

void fn_7100e5a114(UnkIdRecordMap* map) {
    UnkRecordTable* self = reinterpret_cast<UnkRecordTable*>(map);
    if (self->count == self->capacity)
        return;
    UnkRecord60* records =
        static_cast<UnkRecord60*>(self->allocator->Allocate((u64)self->count * sizeof(UnkRecord60), 8, self->flags));
    CStrId* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
    if (UnkRecord60* old = self->values) {
        UnkRecord60* dst = records;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) UnkRecord60(static_cast<UnkRecord60&&>(*old));
            fn_7100e4a1d0(old);
        }
        self->allocator->Free(self->values);
    }
    if (CStrId* old = self->keys) {
        CStrId* dst = ids;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) CStrId(*old);
            old->Reset();
        }
        self->allocator->Free(self->keys);
    }
    self->values = records;
    self->keys = ids;
    self->capacity = self->count;
}
