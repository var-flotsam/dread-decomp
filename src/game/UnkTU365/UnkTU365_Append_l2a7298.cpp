// Unit 365 (navmesh::CNavMeshGenerator): appends a 48-byte element to a fixed array of 128 and
// reports whether it fitted, and whether it is now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkElem_0x30 {
    u32 words[12];
};

struct UnkFixedList_l2a7298 {
    u32 count;
    u8 storage[128 * sizeof(UnkElem_0x30)];

    UnkElem_0x30* begin() { return reinterpret_cast<UnkElem_0x30*>(storage); }
};

struct UnkOwner_l2a7298 {
    u8 pad_0x0[8];
    UnkFixedList_l2a7298 list;  // 0x8
};

// Non-trivial (user copy constructor), so it comes back through the result pointer.
struct UnkAppendResult_l2a7298 {
    u32 code;
    UnkAppendResult_l2a7298(u32 c) : code(c) {}
    UnkAppendResult_l2a7298(const UnkAppendResult_l2a7298& o) : code(o.code) {}
};

UnkAppendResult_l2a7298 fn_71002a7298(UnkOwner_l2a7298* self, const UnkElem_0x30* e) {
    s32 room = 128 - self->list.count;
    if (room > 0) {
        UnkElem_0x30* d = &self->list.begin()[self->list.count];
        for (int i = 0; i < 12; ++i)
            d->words[i] = e->words[i];
        ++self->list.count;
        UnkAppendResult_l2a7298 result(1);
        if (room == 1)
            result.code |= 2;
        return result;
    }
    return UnkAppendResult_l2a7298(2);
}
