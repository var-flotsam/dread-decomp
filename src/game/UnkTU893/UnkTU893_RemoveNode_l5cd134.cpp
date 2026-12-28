// Unit 893: removes the first node holding `value` from a singly linked list and frees it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkNode_71005cd134 {
    void* value;
    UnkNode_71005cd134* next;
};

struct UnkOwner_71005cd134 {
    u8 pad_0x0[0x10];
    u32 count;                    // 0x10
    UnkNode_71005cd134* head;     // 0x18
    UnkNode_71005cd134* tail;     // 0x20
    base::IAllocator* allocator;  // 0x28

    s32 IndexOf(void* v) const {
        u32 index = 0;
        for (UnkNode_71005cd134* n = head; n; n = n->next) {
            if (n->value == v)
                return index;
            ++index;
        }
        return -1;
    }
};

void fn_71005cd134(UnkOwner_71005cd134* self, void* value) {
    if (!self->head)
        return;
    if (self->IndexOf(value) < 0)
        return;
    UnkNode_71005cd134* node = self->head;
    for (; node; node = node->next) {
        if (node->value == value)
            break;
    }
    if (!node)
        return;
    UnkNode_71005cd134* prev = nullptr;
    UnkNode_71005cd134* cur = self->head;
    UnkNode_71005cd134* next;
    UnkNode_71005cd134* last = nullptr;
    for (;;) {
        if (!cur)
            return;
        prev = last;
        next = cur->next;
        if (cur == node)
            break;
        last = cur;
        cur = next;
    }
    if (prev) {
        prev->next = next;
        if (self->tail == node)
            self->tail = prev;
    } else {
        self->head = next;
    }
    if (--self->count == 0) {
        self->head = nullptr;
        self->tail = nullptr;
    }
    self->allocator->Free(node);
}
