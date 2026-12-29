// Reserve and shrink-to-fit of a container of two parallel arrays (0xa8-byte records and string
// ids) sharing a count and capacity: both are reallocated, the records moved over and the old
// ones destroyed (their arrays freed), the ids moved (reserve) or copied (shrink) and the old ones
// released, and the old arrays freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkMovableStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkArray_untyped.h"
#include "game/UnkBounds.h"
#include "types.h"

using namespace base::global;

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

struct UnkRecordIdArray {
    UnkRecordA8* records;
    UnkMovableStrId* ids;
    u32 count;
    u32 capacity;
    u32 field_0x18;
    u32 flags;
    base::IAllocator* allocator;
};

// NON_MATCHING(minor): the original keeps a 32-bit record counter (ours is widened to 64 bits),
// and in the ids loop x8 and x9 are swapped.
void fn_7100e5f348(UnkRecordIdArray* self, u32 n) {
    if (self->capacity >= n)
        return;
    auto* records = static_cast<UnkRecordA8*>(self->allocator->Allocate((u64)n * sizeof(UnkRecordA8), 8, self->flags));
    auto* ids = static_cast<UnkMovableStrId*>(
        self->allocator->Allocate((u64)n * sizeof(UnkMovableStrId), 8, self->flags));
    if (UnkRecordA8* old = self->records) {
        for (u32 i = 0; i < self->count; ++i) {
            new (&records[i]) UnkRecordA8(static_cast<UnkRecordA8&&>(old[i]));
            old[i].~UnkRecordA8();
        }
        self->allocator->Free(self->records);
    }
    if (UnkMovableStrId* old = self->ids) {
        UnkMovableStrId* dst = ids;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) UnkMovableStrId(static_cast<UnkMovableStrId&&>(*old));
            old->~UnkMovableStrId();
        }
        self->allocator->Free(self->ids);
    }
    self->records = records;
    self->ids = ids;
    self->capacity = n;
}

// NON_MATCHING(minor): as fn_7100e5f348 for the record counter; in the ids loop the original
// steps a pointer to the old id alongside the index, ours addresses it by the index.
void fn_7100e5f748(UnkRecordIdArray* self) {
    if (self->count == self->capacity)
        return;
    auto* records = static_cast<UnkRecordA8*>(
        self->allocator->Allocate((u64)self->count * sizeof(UnkRecordA8), 8, self->flags));
    auto* ids = static_cast<UnkMovableStrId*>(
        self->allocator->Allocate((u64)self->count * sizeof(UnkMovableStrId), 8, self->flags));
    if (UnkRecordA8* old = self->records) {
        for (u32 i = 0; i < self->count; ++i) {
            new (&records[i]) UnkRecordA8(static_cast<UnkRecordA8&&>(old[i]));
            old[i].~UnkRecordA8();
        }
        self->allocator->Free(self->records);
    }
    if (UnkMovableStrId* old = self->ids) {
        UnkMovableStrId* dst = ids;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) UnkMovableStrId(*old);
            old->~UnkMovableStrId();
        }
        self->allocator->Free(self->ids);
    }
    self->records = records;
    self->ids = ids;
    self->capacity = self->count;
}
