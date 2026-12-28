// Unit 2566 (CMinimapManager::CTunableMinimapManager): erases a record from the keyed array of 0x118-byte records
// by u32 key: the record is destroyed (fn_7100ea7034) and the last one, with its key, moved into its place; returns
// the record now at that place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CRntString;

// A string moved by its move constructor (fn_710007eab4).
struct UnkMovedString_lea5d7c {
    u8 data[0x30];

    UnkMovedString_lea5d7c(UnkMovedString_lea5d7c&& other) {
        CRntString_MoveConstruct(reinterpret_cast<CRntString*>(this), reinterpret_cast<CRntString*>(&other));
    }
};

struct UnkPair_lea5d7c {
    f32 field_0x0[2];
};
struct UnkWords5_lea5d7c {
    u32 field_0x0[5];
};
struct UnkWords3_lea5d7c {
    u32 field_0x0[3];
};
struct UnkHalves3_lea5d7c {
    u16 field_0x0[3];
};

// The record's second half, from +0x40.
struct UnkRecordTail_lea5d7c {
    UnkWords5_lea5d7c field_0x0;
    u32 unk_0x14;
    UnkMovedString_lea5d7c field_0x18;
    u32 field_0x48;
    u32 unk_0x4c;
    UnkWords3_lea5d7c field_0x50;
    UnkBufferString<0x20, g_unk_7101a1b5a0> field_0x60;
    u32 field_0xc8;
    u32 unk_0xcc;
    UnkHalves3_lea5d7c field_0xd0;

    UnkRecordTail_lea5d7c(UnkRecordTail_lea5d7c&& other)
        : field_0x0(other.field_0x0), field_0x18(static_cast<UnkMovedString_lea5d7c&&>(other.field_0x18)),
          field_0x48(other.field_0x48), field_0x50(other.field_0x50), field_0x60(other.field_0x60),
          field_0xc8(other.field_0xc8), field_0xd0(other.field_0xd0) {}
};

struct UnkRecord118_lea5d7c {
    UnkPair_lea5d7c field_0x0;
    UnkMovedStrId field_0x8;
    UnkMovedStrId field_0x10;
    UnkMovedStrId field_0x18;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 unk_0x3c;
    UnkRecordTail_lea5d7c field_0x40;

    UnkRecord118_lea5d7c(UnkRecord118_lea5d7c&& other)
        : field_0x0(other.field_0x0), field_0x8(static_cast<UnkMovedStrId&&>(other.field_0x8)),
          field_0x10(static_cast<UnkMovedStrId&&>(other.field_0x10)),
          field_0x18(static_cast<UnkMovedStrId&&>(other.field_0x18)), field_0x20(other.field_0x20),
          field_0x24(other.field_0x24), field_0x28(other.field_0x28), field_0x2c(other.field_0x2c),
          field_0x30(other.field_0x30), field_0x34(other.field_0x34), field_0x38(other.field_0x38),
          field_0x40(static_cast<UnkRecordTail_lea5d7c&&>(other.field_0x40)) {}
};
static_assert(sizeof(UnkRecord118_lea5d7c) == 0x118, "UnkRecord118_lea5d7c layout");

static inline void Destroy(UnkRecord118_lea5d7c* record) { fn_7100ea7034(reinterpret_cast<UnkRecord118*>(record)); }

struct UnkRecordArray_lea5d7c {
    UnkRecord118_lea5d7c* values;
    u32* keys;
    u32 count;
    u32 capacity;

    // Destroys `record` and moves the last one into its place; returns the record now there.
    UnkRecord118_lea5d7c* SwapErase(UnkRecord118_lea5d7c* record) {
        s64 index = record - values;
        Destroy(&values[static_cast<u32>(index)]);
        u32 last = count - 1;
        if (last != static_cast<u32>(index)) {
            new (&values[static_cast<u32>(index)])
                UnkRecord118_lea5d7c(static_cast<UnkRecord118_lea5d7c&&>(values[last]));
            Destroy(&values[count - 1]);
            keys[static_cast<u32>(index)] = keys[count - 1];
            last = count - 1;
        }
        count = last;
        return &values[static_cast<u32>(index)];
    }
};

void* fn_7100ea5d7c(char* self, void* record) {
    return reinterpret_cast<UnkRecordArray_lea5d7c*>(self)->SwapErase(static_cast<UnkRecord118_lea5d7c*>(record));
}
