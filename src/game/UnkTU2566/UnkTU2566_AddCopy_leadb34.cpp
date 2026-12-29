// Unit 2566 (CMinimapManager::CTunableMinimapManager): appends a u32 key and a copy of a 0x118-byte record to the
// keyed array, growing it by its step when full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CStrId;

// As src/game/CMinimapManager/CTunableMinimapManager_Reserve118_b49.cpp defines it.
struct UnkKeyed118Array_b49;

namespace {

struct UnkWords5_leadb34 {
    u32 field_0x0[5];
};
struct UnkWords3_leadb34 {
    u32 field_0x0[3];
};
struct UnkHalves3_leadb34 {
    u16 field_0x0[3];
};

// The record's second half, from +0x40.
struct UnkRecordTail_leadb34 {
    UnkWords5_leadb34 field_0x0;
    u32 unk_0x14;
    CRntString field_0x18;
    u32 field_0x48;
    u32 unk_0x4c;
    UnkWords3_leadb34 field_0x50;
    UnkBufferString<0x20, g_unk_7101a1b5a0> field_0x60;
    u32 field_0xc8;
    u32 unk_0xcc;
    UnkHalves3_leadb34 field_0xd0;

    UnkRecordTail_leadb34(const UnkRecordTail_leadb34& other)
        : field_0x0(other.field_0x0), field_0x18(other.field_0x18), field_0x48(other.field_0x48),
          field_0x50(other.field_0x50), field_0x60(other.field_0x60), field_0xc8(other.field_0xc8),
          field_0xd0(other.field_0xd0) {}
};

struct UnkRecord118_leadb34 {
    u64 field_0x0;
    CStrId field_0x8;
    CStrId field_0x10;
    CStrId field_0x18;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 unk_0x3c;
    UnkRecordTail_leadb34 field_0x40;

    UnkRecord118_leadb34(const UnkRecord118_leadb34& other)
        : field_0x0(other.field_0x0), field_0x8(other.field_0x8), field_0x10(other.field_0x10),
          field_0x18(other.field_0x18), field_0x20(other.field_0x20), field_0x24(other.field_0x24),
          field_0x28(other.field_0x28), field_0x2c(other.field_0x2c), field_0x30(other.field_0x30),
          field_0x34(other.field_0x34), field_0x38(other.field_0x38), field_0x40(other.field_0x40) {}
};
static_assert(sizeof(UnkRecord118_leadb34) == 0x118, "UnkRecord118_leadb34 layout");

// Appends a copy of `record` under `key`.
inline void Add(CRntSmallDictionary<u32, UnkRecord118_leadb34>* records, const u32* key,
                const UnkRecord118_leadb34* record) {
    if (records->count == records->capacity)
        fn_7100eae334(reinterpret_cast<UnkKeyed118Array_b49*>(records), records->step + records->count);
    u32* slot = &records->keys[records->count];
    *slot = *key;
    new (&records->values[records->count]) UnkRecord118_leadb34(*record);
    ++records->count;
}

}  // namespace

void fn_7100eadb34(void* self, const u32* key, const void* record) {
    Add(static_cast<CRntSmallDictionary<u32, UnkRecord118_leadb34>*>(self), key,
        static_cast<const UnkRecord118_leadb34*>(record));
}
