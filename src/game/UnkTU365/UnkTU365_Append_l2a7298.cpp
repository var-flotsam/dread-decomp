// Unit 365 (navmesh::CNavMeshGenerator): appends a 48-byte element to a fixed array of 128 and
// reports whether it fitted, and whether it is now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkElem_0x30 {
    u32 words[12];
};

struct UnkFixedList_l2a7298 {
    u32 count;
    UnkElem_0x30 items[128];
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

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkAppendResult_l2a7298 fn_71002a7298(UnkOwner_l2a7298* self, const UnkElem_0x30* e) {
    UnkFixedList_l2a7298* l = &self->list;
    s32 room = (s32)(128u - l->count);
    if (room < 1)
        return UnkAppendResult_l2a7298(2);
    UnkElem_0x30* d = &l->items[l->count];
    for (int i = 0; i < 12; ++i)
        d->words[i] = e->words[i];
    l->count += 1;
    return UnkAppendResult_l2a7298(room == 1 ? 3 : 1);
}
