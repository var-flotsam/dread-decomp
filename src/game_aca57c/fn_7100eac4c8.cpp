// Copy and move constructors of a record holding three string ids (taken over by the move,
// leaving the pool's empty string), plain values copied as blocks, an object copied or moved out
// of line (fn_710007ea60, fn_710007eab4) and a string with 0x20 bytes of inline storage (always
// copied). Also a word/record pair's constructors.
#include <new>

#include "UnkBufferString.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

using UnkString20 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

// Plain bytes copied as one block.
template <u32 N, u32 Align>
struct alignas(Align) UnkBlock_7100eac4c8 {
    u8 bytes[N];

    inline UnkBlock_7100eac4c8(const UnkBlock_7100eac4c8& other) { __builtin_memcpy(bytes, other.bytes, N); }
};

struct UnkObject30 {
    u64 field_0x0[6];

    UnkObject30(const UnkObject30& other) {
        CRntString_CopyConstruct(reinterpret_cast<base::UnkNamedEntry*>(this), reinterpret_cast<const base::UnkNamedEntry*>(&other));
    }
    UnkObject30(UnkObject30&& other) {
        CRntString_MoveConstruct(reinterpret_cast<base::global::CRntString*>(this),
                      reinterpret_cast<base::global::CRntString*>(&other));
    }
};

template <class Id>
struct UnkIdsObjectString {
    u64 field_0x0;
    Id field_0x8;
    Id field_0x10;
    Id field_0x18;
    UnkBlock_7100eac4c8<4, 4> field_0x20[7];
    UnkBlock_7100eac4c8<0x14, 8> field_0x40;
    UnkObject30 field_0x58;
    UnkBlock_7100eac4c8<4, 4> field_0x88;
    UnkBlock_7100eac4c8<0xc, 8> field_0x90;
    UnkString20 field_0xa0;
    UnkBlock_7100eac4c8<4, 4> field_0x108;
    UnkBlock_7100eac4c8<6, 8> field_0x110;
};
using UnkCopiedRecord = UnkIdsObjectString<base::global::CStrId>;
using UnkMovedRecord = UnkIdsObjectString<UnkMovedStrId>;
static_assert(sizeof(UnkCopiedRecord) == 0x118, "UnkIdsObjectString layout");

void fn_7100eac378(UnkCopiedRecord* self, const UnkCopiedRecord* other) { new (self) UnkCopiedRecord(*other); }
void fn_7100eac4c8(UnkMovedRecord* self, UnkMovedRecord* other) {
    new (self) UnkMovedRecord(static_cast<UnkMovedRecord&&>(*other));
}

struct UnkWordRecordPair {
    u32 key;
    UnkCopiedRecord value;

    __attribute__((always_inline)) UnkWordRecordPair(const u32& key, const UnkCopiedRecord& value)
        : key(key), value(value) {}
    __attribute__((always_inline)) UnkWordRecordPair(const UnkWordRecordPair& other)
        : key(other.key), value(other.value) {}
};

// NON_MATCHING(functional): Operations differ from the original (the original copies the 0x14-byte block at 0x48 with single loads and stores, ours pairs them, and registers differ); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100ead774(UnkWordRecordPair* self, const UnkWordRecordPair* other) { new (self) UnkWordRecordPair(*other); }
// NON_MATCHING(functional): Operations differ from the original (as fn_7100ead774, and the source and destination swap registers); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100ead8d4(UnkWordRecordPair* self, const u32* key, const UnkCopiedRecord* value) {
    new (self) UnkWordRecordPair(*key, *value);
}
