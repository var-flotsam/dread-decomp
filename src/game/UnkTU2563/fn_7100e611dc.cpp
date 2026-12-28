// CMinimapData's unit (2563): shrinks an array of 0x80-byte records (an id and an array pair each) with a
// string id per record alongside to its count: the records are moved and destroyed, the ids copied and
// released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;

struct UnkIdPairRecord_le611dc {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    CStrId id;
    UnkFreedVectorPair pair;
    u32 field_0x78;
};
static_assert(sizeof(UnkIdPairRecord_le611dc) == 0x80, "");

using UnkIdPairRecordArray_le611dc = base::global::CRntSmallDictionary<CStrId, UnkIdPairRecord_le611dc>;

// The array's type as its caller (src/game_aca57c/fn_7100e5f64c.cpp) declares it.
template <u32 Size>
struct UnkRecordIdArray;

void fn_7100e611dc(UnkRecordIdArray<0x80>* array) {
    UnkIdPairRecordArray_le611dc* self = reinterpret_cast<UnkIdPairRecordArray_le611dc*>(array);
    if (self->count == self->capacity)
        return;
    UnkIdPairRecord_le611dc* records = static_cast<UnkIdPairRecord_le611dc*>(
        self->allocator->Allocate((u64)self->count * sizeof(UnkIdPairRecord_le611dc), 8, self->flags));
    CStrId* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
    if (UnkIdPairRecord_le611dc* old = self->values) {
        UnkIdPairRecord_le611dc* dst = records;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++old) {
            dst->field_0x0 = old->field_0x0;
            dst->field_0x4 = old->field_0x4;
            dst->field_0x8 = old->field_0x8;
            dst->field_0xc = old->field_0xc;
            new (&dst->id) StrIdBase(old->id);
            old->id.data = &g_string_pool->empty;
            new (&dst->pair) UnkFreedVectorPair(static_cast<UnkFreedVectorPair&&>(old->pair));
            dst->field_0x78 = old->field_0x78;
            old->pair.~UnkFreedVectorPair();
            old->id.Reset();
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
