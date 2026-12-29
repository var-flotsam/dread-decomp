// Unit 822: removes the first node holding `value` from a singly linked list and frees it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPtrListNode.h"
#include "types.h"

struct UnkOwner_710057a2c4 {
    u8 pad_0x0[0x10];
    u32 count;                    // 0x10
    UnkPtrListNode* head;         // 0x18
    UnkPtrListNode* tail;         // 0x20
    base::IAllocator* allocator;  // 0x28
};

void fn_710057a2c4(UnkOwner_710057a2c4* self, void* value) {
    u32 index = 0;
    UnkPtrListNode* it = self->head;
    for (; it; it = it->next) {
        if (it->value == value)
            break;
        ++index;
    }
    if (!it || (s32)index < 0)
        return;
    UnkPtrListNode* node = self->head;
    for (; node; node = node->next) {
        if (node->value == value)
            break;
    }
    if (!node)
        return;
    UnkPtrListNode* prev = nullptr;
    UnkPtrListNode* cur = self->head;
    UnkPtrListNode* next;
    UnkPtrListNode* last = nullptr;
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
