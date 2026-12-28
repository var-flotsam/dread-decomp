// Grows a growable array of words to the requested element count and zero-fills the new elements;
// a smaller request only shortens the count.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkSource_2b6850 {
    u8 pad_0x0[0x38];
    u32 field_0x38;
};

struct UnkHolder_2b6850 {
    u8 pad_0x0[0x10];
    base::global::CRntVector<u32> field_0x10;
};

void fn_71002b6850(UnkHolder_2b6850* self, const UnkSource_2b6850* source) {
    u32 n = source->field_0x38;
    if (n == 0)
        return;
    base::global::CRntVector<u32>& v = self->field_0x10;
    u32 count = v.count;
    if (count >= n) {
        if (count > n)
            v.count = n;
        return;
    }
    u32* p;
    if (v.capacity < n) {
        p = static_cast<u32*>(v.allocator->Allocate((u64)n * sizeof(u32), 8, v.flags));
        if (v.data) {
            __builtin_memcpy(p, v.data, (u64)v.count * sizeof(u32));
            v.allocator->Free(v.data);
        }
        count = v.count;
        v.data = p;
        v.capacity = n;
    } else {
        p = v.data;
    }
    __builtin_memset(&p[count], 0, (u64)(n - count) * sizeof(u32));
    v.count = n;
}
