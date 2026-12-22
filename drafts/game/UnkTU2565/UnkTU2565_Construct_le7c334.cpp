// Unit 2565: constructor of an object holding an empty string id and a hash table whose buckets
// start as all ones. Names and layouts are placeholders.
#include <cstring>
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkTU2563.h"
#include "types.h"

using base::global::CStrId;

struct UnkHashIndex_le7c334 {
    u32 field_0x0;
    u32 field_0x4;
    u64 field_0x8;
    u32* field_0x10;
    u32 field_0x18;

    UnkHashIndex_le7c334(u32* buckets, u32 count)
        : field_0x0(0x2f9b8),
          field_0x4(count),
          field_0x8(0x2f9b8),
          field_0x10(buckets),
          field_0x18(count - 1) {
        memset(buckets, 0xff, count * sizeof(u32));
    }
};

struct UnkHashTable_le7c334 {
    u64 field_0x0 = 0;
    void** vtable = g_unk_7101aa9d38 + 2;
    u32 slots[0x17ce];          // 0x10
    UnkHashIndex_le7c334 index{slots, 0x17ce};  // 0x5f48
};

struct UnkObject_le7c334 {
    CStrId name;
    u64 field_0x8 = 0;
    UnkHashTable_le7c334 table;  // 0x10
};

void fn_7100e7c334(UnkObject_le7c334* self) {
    new (self) UnkObject_le7c334();
}
