// Unit 822: removes the first node holding `value` from a singly linked list and frees it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkNode_710057a2c4 {
    void* value;
    UnkNode_710057a2c4* next;
};

struct UnkOwner_710057a2c4 {
    u8 pad_0x0[0x10];
    u32 count;                    // 0x10
    UnkNode_710057a2c4* head;     // 0x18
    UnkNode_710057a2c4* tail;     // 0x20
    base::IAllocator* allocator;  // 0x28
};

void fn_710057a2c4(UnkOwner_710057a2c4* self, void* value) {
    u32 index = 0;
    UnkNode_710057a2c4* it = self->head;
    for (; it; it = it->next) {
        if (it->value == value)
            break;
        ++index;
    }
    if (!it || (s32)index < 0)
        return;
    UnkNode_710057a2c4* node = self->head;
    for (; node; node = node->next) {
        if (node->value == value)
            break;
    }
    if (!node)
        return;
    UnkNode_710057a2c4* prev = nullptr;
    UnkNode_710057a2c4* cur = self->head;
    UnkNode_710057a2c4* next;
    UnkNode_710057a2c4* last = nullptr;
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
