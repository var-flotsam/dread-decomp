// Reserve and shrink-to-fit of a container of two parallel arrays (0xa8-byte records and string
// ids) sharing a count and capacity: both are reallocated, the records moved over and the old
// ones destroyed (their arrays freed), the ids moved (reserve) or copied (shrink) and the old ones
// released, and the old arrays freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkArray_untyped.h"
#include "game/UnkBounds.h"
#include "types.h"

using base::global::CStrId;

struct UnkRecordA8 {
    UnkArray field_0x0;
    u32 field_0x28;
    bool field_0x2c;
    bool field_0x2d;
    UnkBounds field_0x30;
    u32 field_0x40;
    UnkArray field_0x48;
    UnkArray field_0x70;
    u32 field_0x98;
    u32 field_0x9c;
    u32 field_0xa0;
    u32 field_0xa4;

    // The bounds are reset, not moved.
    UnkRecordA8(UnkRecordA8&& other)
        : field_0x0(static_cast<UnkArray&&>(other.field_0x0)), field_0x28(other.field_0x28),
          field_0x2c(other.field_0x2c), field_0x2d(true), field_0x40(other.field_0x40),
          field_0x48(static_cast<UnkArray&&>(other.field_0x48)), field_0x70(static_cast<UnkArray&&>(other.field_0x70)),
          field_0x98(other.field_0x98), field_0x9c(other.field_0x9c), field_0xa0(other.field_0xa0),
          field_0xa4(other.field_0xa4) {}
};
static_assert(sizeof(UnkRecordA8) == 0xa8, "UnkRecordA8 layout");

using UnkRecordIdArray = base::global::CRntSmallDictionary<CStrId, UnkRecordA8>;

void fn_7100e5f348(void* array, u32 n) {
    UnkRecordIdArray* self = static_cast<UnkRecordIdArray*>(array);
    if (self->capacity >= n)
        return;
    auto* records = static_cast<UnkRecordA8*>(self->allocator->Allocate((u64)n * sizeof(UnkRecordA8), 8, self->flags));
    auto* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)n * sizeof(CStrId), 8, self->flags));
    if (UnkRecordA8* old = self->values) {
        UnkRecordA8* dst = records;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) UnkRecordA8(static_cast<UnkRecordA8&&>(*old));
            old->~UnkRecordA8();
        }
        self->allocator->Free(self->values);
    }
    if (CStrId* old = self->keys) {
        CStrId* dst = ids;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            CStrId::MoveConstruct(dst, *old);
            old->Reset();
        }
        self->allocator->Free(self->keys);
    }
    self->values = records;
    self->keys = ids;
    self->capacity = n;
}

// The array's type as its caller (src/game_aca57c/fn_7100e5f64c.cpp) declares it.
template <u32 Size>
struct UnkRecordIdArray_7100e5f64c;

void fn_7100e5f748(UnkRecordIdArray_7100e5f64c<0xa8>* array) {
    UnkRecordIdArray* self = reinterpret_cast<UnkRecordIdArray*>(array);
    if (self->count == self->capacity)
        return;
    auto* records = static_cast<UnkRecordA8*>(
        self->allocator->Allocate((u64)self->count * sizeof(UnkRecordA8), 8, self->flags));
    auto* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
    if (UnkRecordA8* old = self->values) {
        UnkRecordA8* dst = records;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) UnkRecordA8(static_cast<UnkRecordA8&&>(*old));
            old->~UnkRecordA8();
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
