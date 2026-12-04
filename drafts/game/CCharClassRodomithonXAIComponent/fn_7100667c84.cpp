// CCharClassRodomithonXAIComponent's unit (unit 987): erases the element an index iterator names from an
// array of 16-byte plain records, moving the later ones down one, as unit 2747's fn_71011d1cf0 does for
// 8-byte ones. Names and layouts are placeholders.
#include "types.h"

struct UnkPodPair_l667c84 {
    u64 first;
    u64 second;
};

struct UnkPodPairArray_l667c84 {
    UnkPodPair_l667c84* data;
    u32 count;
};

void fn_7100667c84(UnkPodPairArray_l667c84* self, const u32* it) {
    UnkPodPair_l667c84* base = reinterpret_cast<UnkPodPair_l667c84*>(self);
    UnkPodPair_l667c84* p =
        reinterpret_cast<UnkPodPair_l667c84*>(reinterpret_cast<char*>(base) + (u64)*it * sizeof(UnkPodPair_l667c84));
    u32 index = (u32)(p - base);
    if (index < self->count) {
        UnkPodPair_l667c84* pos = self->data + index;
        __builtin_memcpy(pos, pos + 1, (self->count - index - 1) * sizeof(UnkPodPair_l667c84));
        --self->count;
    }
}
