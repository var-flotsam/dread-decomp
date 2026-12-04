// CMinimapManager::CTunableMinimapManager's unit: appends a key and a record (moved in) to the keyed array of
// 0x118-byte records, reserving a step more when it is full, and returns the new last record.
// Names and layouts are placeholders.
#include <new>
#include <string.h>

#include "../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkTU2566.h"
#include "types.h"
#include "game/UnkBufferStringPool.h"

using base::global::CRntString;

// As src/game/logic/collision/CCollider/fn_7100d3d424.cpp declares it.
struct UnkRecord118;

// Copied as a block of N bytes.
template <u32 N>
struct UnkBlock118 {
    u8 data[N];

    __attribute__((always_inline)) UnkBlock118(const UnkBlock118& other) { __builtin_memcpy(this, &other, N); }
};

// A string moved by its move constructor (fn_710007eab4).
struct UnkMovedString118 {
    u8 data[0x30];

    __attribute__((always_inline)) UnkMovedString118(UnkMovedString118&& other) {
        CRntString_MoveConstruct(reinterpret_cast<CRntString*>(this), reinterpret_cast<CRntString*>(&other));
    }
};

// Padding a move leaves alone.
struct UnkPad118 {
    u32 data;

    __attribute__((always_inline)) UnkPad118(UnkPad118&&) {}
};

using UnkString20_118 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

struct UnkRecord118_b49 {
    u64 field_0x0;
    UnkMovedStrId field_0x8;
    UnkMovedStrId field_0x10;
    UnkMovedStrId field_0x18;
    UnkBlock118<4> field_0x20[7];
    UnkPad118 pad_0x3c;
    UnkBlock118<0x14> field_0x40;
    UnkPad118 pad_0x54;
    UnkMovedString118 field_0x58;
    UnkBlock118<4> field_0x88;
    UnkPad118 pad_0x8c;
    UnkBlock118<0xc> field_0x90;
    UnkPad118 pad_0x9c;
    UnkString20_118 field_0xa0;
    UnkBlock118<4> field_0x108;
    UnkPad118 pad_0x10c;
    UnkBlock118<6> field_0x110;

    UnkRecord118_b49(UnkRecord118_b49&& other) = default;
};
static_assert(sizeof(UnkRecord118_b49) == 0x118, "UnkRecord118_b49 layout");
static_assert(__builtin_offsetof(UnkRecord118_b49, field_0x110) == 0x110, "UnkRecord118_b49 layout");

struct UnkKeyed118Array_b49 {
    UnkRecord118_b49* values;
    u32* keys;
    u32 count;
    u32 capacity;
    u32 field_0x18;
    u32 flags;
    base::IAllocator* allocator;
};

void fn_7100eae334(UnkKeyed118Array_b49* self, u32 capacity);

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
UnkRecord118_b49* fn_7100eae988(UnkKeyed118Array_b49* self, const u32* key, UnkRecord118_b49* record) {
    if (self->count == self->capacity)
        fn_7100eae334(self, self->count + self->field_0x18);
    u32* keys = self->keys;
    keys[self->count] = *key;
    UnkRecord118_b49* dst = &self->values[self->count];
    new (dst) UnkRecord118_b49(static_cast<UnkRecord118_b49&&>(*record));
    u32 n = ++self->count;
    UnkRecord118_b49* end = &self->values[n];
    return n ? end - 1 : end;
}
