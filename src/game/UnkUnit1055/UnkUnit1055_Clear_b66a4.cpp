// Unit 1055 of tools/tu_map.py (no class name): clears the object: drops the reference at +0x8,
// then frees every node of the list at +0x20 (each node's reference dropped first) through the
// allocator at +0x30, and resets the count and the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkRefNode_b66a4 {
    UnkRefObject* obj;
    UnkRefNode_b66a4* next;  // 0x8
};

struct UnkUnit1055Object_b66a4 {
    u8 pad_0x0[0x8];
    UnkRefObject* ref;  // 0x8
    u8 pad_0x10[0x8];
    u32 count;  // 0x18
    u8 pad_0x1c[4];
    UnkRefNode_b66a4* head;  // 0x20
    UnkRefNode_b66a4* tail;  // 0x28
    base::IAllocator* allocator;  // 0x30
};

static inline void Release_b66a4(UnkRefObject* p) {
    if (--p->ref_count == 0)
        p->vf_0x10();
}

bool fn_71006bd074(UnkUnit1055Object_b66a4* self) {
    if (self->ref) {
        Release_b66a4(self->ref);
        self->ref = nullptr;
    }
    for (UnkRefNode_b66a4* n = self->head; n;) {
        UnkRefNode_b66a4* cur = n;
        n = n->next;
        if (cur->obj)
            Release_b66a4(cur->obj);
        self->allocator->Free(cur);
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
    return true;
}
