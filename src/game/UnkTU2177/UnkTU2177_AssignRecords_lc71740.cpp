// Unit 2177: assignment of an in-place counted array of 0x28-byte records.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "types.h"

namespace {

struct UnkBlock_lc71740 {
    u32 v[5];
};

// Four bytes copied one by one, probably a colour. The code shows that one of the record's 32-bit fields is
// built from smaller parts, but not which one: field_0x0 as this type gives the same bytes.
struct UnkByteColor {
    UnkByteColor(u8 red, u8 green, u8 blue, u8 alpha) : r(red), g(green), b(blue), a(alpha) {}
    UnkByteColor(const UnkByteColor& o) : UnkByteColor(o.r, o.g, o.b, o.a) {}
    UnkByteColor& operator=(const UnkByteColor& o) = default;

    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct UnkRecord_lc71740 {
    UnkRecord_lc71740(const UnkRecord_lc71740& o)
        : field_0x0(o.field_0x0), field_0x4(o.field_0x4), field_0x8(o.field_0x8), field_0x1c(o.field_0x1c),
          field_0x20(o.field_0x20), field_0x24(o.field_0x24) {}

    UnkRecord_lc71740& operator=(const UnkRecord_lc71740& o) {
        field_0x0 = o.field_0x0;
        field_0x4 = o.field_0x4;
        field_0x8 = o.field_0x8;
        field_0x1c = o.field_0x1c;
        field_0x20 = o.field_0x20;
        field_0x24 = o.field_0x24;
        return *this;
    }

    u32 field_0x0;
    u32 field_0x4;
    UnkBlock_lc71740 field_0x8;
    UnkByteColor field_0x1c;
    u32 field_0x20;
    u16 field_0x24;
};
static_assert(sizeof(UnkRecord_lc71740) == 0x28, "UnkRecord_lc71740 placeholder layout");

}  // namespace

// The records follow the count in place; the capacity is not known here.
struct UnkRecordArray_lc71740 {
    UnkRecord_lc71740& At(u32 index) { return reinterpret_cast<UnkRecord_lc71740*>(storage)[index]; }
    const UnkRecord_lc71740* Data() const { return reinterpret_cast<const UnkRecord_lc71740*>(storage); }

    u32 count;
    alignas(4) u8 storage[1];
};

// Assigns over the records both arrays have, then copy-constructs the rest.
void fn_7100c71740(UnkRecordArray_lc71740* dst, const UnkRecordArray_lc71740* src) {
    if (dst == src)
        return;
    u32 old = dst->count;
    if (old > src->count) {
        for (u64 i = 0; i < src->count; ++i)
            dst->At(i) = src->Data()[i];
    } else {
        for (u64 i = 0; i < old; ++i)
            dst->At(i) = src->Data()[i];
    }
    for (u64 i = old; i < src->count; ++i) {
        new (&dst->At(i)) UnkRecord_lc71740(src->Data()[i]);
        dst->count = i + 1;
    }
    dst->count = src->count;
}
