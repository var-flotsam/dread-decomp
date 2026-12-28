// game::logic::collision::CBroadphaseObject: appends a (filter, mask) pair to the object's list
// unless the object is locked or the pair is already listed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "types.h"

struct UnkCollisionNode_ovb0107;

struct UnkPairNode_ld35b14 {
    void* filter;
    u32 mask;
    UnkPairNode_ld35b14* next;
};

struct UnkBroadphaseObject_ld35b14 {
    u8 pad_0x0[0xf8];
    base::UnkLinkedList<UnkPairNode_ld35b14> pairs;
    u8 locked;
};
static_assert(__builtin_offsetof(UnkBroadphaseObject_ld35b14, locked) == 0x120, "");

// Position of the pair in the list, or -1.
static s32 IndexOf(UnkBroadphaseObject_ld35b14* self, u32 mask, void* filter) {
    u32 i = 0;
    for (UnkPairNode_ld35b14* n = self->pairs.head; n; n = n->next, ++i)
        if (n->filter == filter && n->mask == mask)
            return i;
    return -1;
}

void fn_7100d35b14(UnkCollisionNode_ovb0107* node, u32 mask, void* filter) {
    auto* self = reinterpret_cast<UnkBroadphaseObject_ld35b14*>(node);
    if (self->locked)
        return;
    if (IndexOf(self, mask, filter) >= 0)
        return;
    auto* pair = static_cast<UnkPairNode_ld35b14*>(
        self->pairs.allocator->Allocate(sizeof(UnkPairNode_ld35b14), 8, self->pairs.flags));
    if (!pair)
        return;
    pair->filter = filter;
    pair->mask = mask;
    pair->next = nullptr;
    self->pairs.PushBack(pair);
}
