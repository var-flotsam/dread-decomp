// Unit 2177: assignment of a counted array of 0x28-byte records.
// Names and layouts are placeholders.
#include "types.h"

struct UnkPair {
    u32 v[5];
};

struct UnkRecord {
    u32 field_0x0;
    u32 field_0x4;
    UnkPair field_0x8;
    u32 field_0x1c;
    u32 field_0x20;
    u16 field_0x24;

    UnkRecord& operator=(const UnkRecord& o) {
        field_0x0 = o.field_0x0;
        field_0x4 = o.field_0x4;
        field_0x8 = o.field_0x8;
        field_0x1c = o.field_0x1c;
        field_0x20 = o.field_0x20;
        field_0x24 = o.field_0x24;
        return *this;
    }
};

struct UnkRecordArray {
    u32 count;
    UnkRecord items[1];
};

void fn_7100c71740(UnkRecordArray* dst, UnkRecordArray* src) {
    if (dst == src)
        return;
    u32 old = dst->count;
    if (old > src->count) {
        for (u64 i = 0; i < src->count; i++)
            dst->items[i] = src->items[i];
    } else {
        for (u64 i = 0; i < old; i++)
            dst->items[i] = src->items[i];
        for (u32 i = old; i < src->count; i++) {
            dst->items[i] = src->items[i];
            dst->count = i + 1;
        }
    }
    dst->count = src->count;
}
