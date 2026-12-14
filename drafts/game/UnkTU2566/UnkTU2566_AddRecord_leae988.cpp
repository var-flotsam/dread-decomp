// Unit 2566 (CMinimapManager::CTunableMinimapManager): appends a u32 key and a 0x118-byte record (moved in) to the
// keyed array, growing it by its step when full, and returns the new last record. Names and layouts are
// placeholders.
#include <new>

#include "../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

using base::global::CRntString;

// As src/game/CMinimapManager/CTunableMinimapManager_Reserve118_b49.cpp defines it.
struct UnkKeyed118Array_b49;
void fn_7100eae334(UnkKeyed118Array_b49* self, u32 capacity);

// A string moved by its move constructor (fn_710007eab4).
struct UnkMovedString_leae988 {
    u8 data[0x30];

    UnkMovedString_leae988(UnkMovedString_leae988&& other) {
        CRntString_MoveConstruct(reinterpret_cast<CRntString*>(this), reinterpret_cast<CRntString*>(&other));
    }
};

struct UnkWords5_leae988 {
    u32 field_0x0[5];
};
struct UnkWords3_leae988 {
    u32 field_0x0[3];
};
struct UnkHalves3_leae988 {
    u16 field_0x0[3];
};

// The record's second half, from +0x40.
struct UnkRecordTail_leae988 {
    UnkWords5_leae988 field_0x0;
    u32 unk_0x14;
    UnkMovedString_leae988 field_0x18;
    u32 field_0x48;
    u32 unk_0x4c;
    UnkWords3_leae988 field_0x50;
    UnkBufferString<0x20, g_unk_7101a1b5a0> field_0x60;
    u32 field_0xc8;
    u32 unk_0xcc;
    UnkHalves3_leae988 field_0xd0;

    UnkRecordTail_leae988(UnkRecordTail_leae988&& other)
        : field_0x0(other.field_0x0), field_0x18(static_cast<UnkMovedString_leae988&&>(other.field_0x18)),
          field_0x48(other.field_0x48), field_0x50(other.field_0x50), field_0x60(other.field_0x60),
          field_0xc8(other.field_0xc8), field_0xd0(other.field_0xd0) {}
};

struct UnkRecord118_leae988 {
    u64 field_0x0;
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
    UnkRecordTail_leae988 field_0x40;

    UnkRecord118_leae988(UnkRecord118_leae988&& other)
        : field_0x0(other.field_0x0), field_0x8(static_cast<UnkMovedStrId&&>(other.field_0x8)),
          field_0x10(static_cast<UnkMovedStrId&&>(other.field_0x10)),
          field_0x18(static_cast<UnkMovedStrId&&>(other.field_0x18)), field_0x20(other.field_0x20),
          field_0x24(other.field_0x24), field_0x28(other.field_0x28), field_0x2c(other.field_0x2c),
          field_0x30(other.field_0x30), field_0x34(other.field_0x34), field_0x38(other.field_0x38),
          field_0x40(static_cast<UnkRecordTail_leae988&&>(other.field_0x40)) {}
};
static_assert(sizeof(UnkRecord118_leae988) == 0x118, "UnkRecord118_leae988 layout");

struct UnkRecordArray_leae988 {
    UnkRecord118_leae988* values;
    u32* keys;
    u32 count;
    u32 capacity;
    u32 step;
};

UnkRecord118_leae988* fn_7100eae988(UnkRecordArray_leae988* self, const u32* key, UnkRecord118_leae988* record) {
    if (self->count == self->capacity)
        fn_7100eae334(reinterpret_cast<UnkKeyed118Array_b49*>(self), self->step + self->count);
    self->keys[self->count] = *key;
    new (&self->values[self->count]) UnkRecord118_leae988(static_cast<UnkRecord118_leae988&&>(*record));
    u32 n = ++self->count;
    UnkRecord118_leae988* end = &self->values[n];
    return n ? end - 1 : end;
}
