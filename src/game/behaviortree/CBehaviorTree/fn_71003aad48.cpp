// Removes the entry for `key` from a linked list of pending entries. Unless the entry's state
// was 1, a new entry for the key with state 3 is pushed at the front. Returns true only when
// the removed entry had state 1; false when there was no entry or a new one was queued.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkLinkedList.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkNode_71003aad48 {  // vtable g_unk_7101a293d8
    virtual void vf_0x0();
    u32 state;
    void* key;
    UnkNode_71003aad48* next;

    UnkNode_71003aad48(void* k, u32 s) : state(s), key(k), next(nullptr) {}
};

struct UnkStruct_71003aad48 {
    u8 pad_0x0[0x20];
    base::UnkLinkedList<UnkNode_71003aad48> pending;  // 0x20
};

bool fn_71003aad48(UnkStruct_71003aad48* self, void* key) {
    UnkNode_71003aad48* n = self->pending.head;
    for (; n; n = n->next) {
        if (n->key == key)
            break;
    }
    if (!n)
        return false;
    u32 state = n->state;
    self->pending.Remove(n);
    if (state == 1)
        return true;
    void* mem = self->pending.allocator->Allocate(sizeof(UnkNode_71003aad48), 8, self->pending.flags);
    if (!mem)
        return false;
    self->pending.PushFront(new (mem) UnkNode_71003aad48(key, 3));
    return false;
}
