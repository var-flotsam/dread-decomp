// Copy and move constructors of a record holding three string ids (taken over by the move,
// leaving the pool's empty string), plain values, a string copied or moved out of line
// (fn_710007ea60, fn_710007eab4) and a string with 0x20 bytes of inline storage (always copied).
// Also a word/record pair's constructors.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkVec2.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

using UnkString20 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

// The parts of the record, as src/game/UnkTU2566/UnkTU2566_CopyConstruct_leae14c.cpp lays it out.
struct UnkVec2Pair_leac4c8 {
    UnkVec2 field_0x0;
    UnkVec2 field_0x8;
};

struct UnkFloats3_leac4c8 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
};

struct UnkSettings_leac4c8 {
    UnkFloats3_leac4c8 field_0x0;
    UnkString20 field_0x10;
    u32 field_0x78;
};

struct UnkFloatsString_leac4c8 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    alignas(8) CRntString field_0x18;
    f32 field_0x48;
};

struct UnkRecordTail_leac4c8 {
    UnkFloatsString_leac4c8 field_0x0;
    UnkSettings_leac4c8 field_0x50;
    f32 field_0xd0;
    bool field_0xd4;
    bool field_0xd5;
};

template <class Id>
struct UnkIdsRecord_leac4c8 {
    u32 field_0x0;
    s32 field_0x4;
    Id field_0x8;
    Id field_0x10;
    Id field_0x18;
    u32 field_0x20;
    UnkVec2 field_0x24;
    UnkVec2Pair_leac4c8 field_0x2c;
    UnkRecordTail_leac4c8 field_0x40;
};
using UnkCopiedRecord = UnkIdsRecord_leac4c8<CStrId>;
using UnkMovedRecord = UnkIdsRecord_leac4c8<UnkMovedStrId>;
static_assert(sizeof(UnkCopiedRecord) == 0x118, "UnkCopiedRecord layout");

void fn_7100eac378(void* self, const void* other) {
    new (self) UnkCopiedRecord(*static_cast<const UnkCopiedRecord*>(other));
}
void fn_7100eac4c8(void* self, void* other) {
    new (self) UnkMovedRecord(static_cast<UnkMovedRecord&&>(*static_cast<UnkMovedRecord*>(other)));
}

struct UnkWordRecordPair {
    u32 key;
    UnkCopiedRecord value;
};

void fn_7100ead774(UnkWordRecordPair* self, const UnkWordRecordPair* other) {
    self->key = other->key;
    new (&self->value) UnkCopiedRecord(other->value);
}
void fn_7100ead8d4(UnkWordRecordPair* self, const u32* key, const UnkCopiedRecord* value) {
    self->key = *key;
    new (&self->value) UnkCopiedRecord(*value);
}
