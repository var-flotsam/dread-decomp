// Unit 2565: constructor of an object holding an empty string id and a hash table whose buckets
// all start as ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkTU2563.h"
#include "types.h"

using base::global::CStrId;

struct UnkHashIndex_le7c334 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32* field_0x10;
    u32 field_0x18;

    template <u32 N>
    explicit UnkHashIndex_le7c334(u32 (&buckets)[N]) {
        field_0x18 = N - 1;
        field_0x4 = N;
        field_0x8 = 0x2f9b8;
        field_0xc = 0;
        field_0x0 = 0x2f9b8;
        field_0x10 = buckets;
        memset(buckets, 0xff, sizeof(buckets));
    }
};

struct UnkHashTable_le7c334 {
    u64 field_0x0 = 0;
    void** vtable = g_unk_7101aa9d38 + 2;
    u32 buckets[0x17ce];               // 0x10
    UnkHashIndex_le7c334 index{buckets};  // 0x5f48
};

struct UnkObject_le7c334 {
    CStrId name;
    u64 field_0x8 = 0;
    UnkHashTable_le7c334 table;  // 0x10
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100e7c334(UnkObject_le7c334* self) {
    new (self) UnkObject_le7c334();
}
