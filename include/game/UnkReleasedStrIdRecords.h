#pragma once

// Records holding UnkReleasedStrId string ids that the CCollider, CGameBlackboard, CFXPool and
// fn_7100241948 copies of one assignment family move and destroy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/UnkFreedVectorPair.h"
#include "base/UnkReleasedStrId.h"
#include "game/UnkClearedArray.h"
#include "types.h"

// A count followed directly (at +4, packed) by the ids.
#pragma pack(push, 4)
struct UnkCountedIds {
    u32 count;
    UnkReleasedStrId ids[1];
};
#pragma pack(pop)

struct UnkIdValues {
    UnkReleasedStrId id;
    u32 field_0x8;
    u32 field_0xc;

    UnkIdValues(UnkIdValues&& other)
        : id(static_cast<UnkReleasedStrId&&>(other.id)), field_0x8(other.field_0x8), field_0xc(other.field_0xc) {}
};

struct UnkIdValues4 {
    UnkReleasedStrId id;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;

    UnkIdValues4(UnkIdValues4&& other)
        : id(static_cast<UnkReleasedStrId&&>(other.id)), field_0x8(other.field_0x8), field_0xc(other.field_0xc),
          field_0x10(other.field_0x10), field_0x14(other.field_0x14) {}
};

struct UnkIdArrayOwner {
    u8 unk_0x0[0xd642f0];
    UnkClearedArray<UnkReleasedStrId> ids;
};

struct UnkIdPairValue {
    UnkReleasedStrId first;
    UnkReleasedStrId second;
    u32 field_0x10;
};

// Move-assignment of six values, an id and a half-word.
struct UnkValuesIdRecord {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    UnkReleasedStrId id;
    u16 field_0x20;
};

struct UnkValuesIdArrayRecord {
    u32 field_0x0;
    u32 field_0x4;
    UnkMovedArray<UnkReleasedStrId> ids;
};

// Move-assignment of a value, an id and an array of ids.
struct UnkValueIdIdArrayRecord {
    u32 field_0x0;
    UnkReleasedStrId id;
    UnkMovedArray<UnkReleasedStrId> ids;
};

// Move-assignment of an array of records holding a value, an id and an array of ids (which
// frees its storage).
struct UnkFreedIdArray {
    UnkReleasedStrId* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    ~UnkFreedIdArray() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].~UnkReleasedStrId();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkIdArrayRecord {
    u64 field_0x0;
    UnkReleasedStrId id;
    UnkFreedIdArray ids;
};

// Move-assignment of an id, four values and a large plain block.
struct UnkIdValuesBlock {
    UnkReleasedStrId id;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u64 unk_0x18;
    u8 data[0x5f54];
};
