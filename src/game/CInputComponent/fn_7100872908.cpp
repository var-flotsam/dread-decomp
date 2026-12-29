// Removes the first node holding `value` from the singly linked list at +0xaa0 (count, head,
// tail, allocator), clearing head and tail when it becomes empty, and frees the node.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPtrListNode.h"
#include "types.h"

struct UnkOwner_7100872908 {
    u8 pad_0x0[0xaa8];
    u32 count;             // 0xaa8
    UnkPtrListNode* head;  // 0xab0
    UnkPtrListNode* tail;  // 0xab8
    base::IAllocator* allocator;  // 0xac0
};

void fn_7100872908(UnkOwner_7100872908* self, void* value) {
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
