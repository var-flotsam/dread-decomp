// Unit 88 (tools/tu_map.py): adds a value at the front of (fn_71000ea374) and removes the first node of a singly linked queue (count +0x150, head +0x158,
// tail +0x160), freeing it through the allocator at +0x168; the tail follows the head when the queue
// empties.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPtrListNode.h"

struct UnkQueueOwner_b47 {
    u8 pad_0x0[0x150];
    u32 count;                    // 0x150
    UnkPtrListNode* head;         // 0x158
    UnkPtrListNode* tail;         // 0x160
    base::IAllocator* allocator;  // 0x168
    u32 flags;                      // 0x170
};

void fn_71000ea3e8(UnkQueueOwner_b47* self) {
    UnkPtrListNode* node = self->head;
    if (!node)
        return;
    self->head = node->next;
    self->allocator->Free(node);
    if (--self->count == 0)
        self->tail = self->head;
}

void fn_71000ea374(UnkQueueOwner_b47* self, void* value) {
    if (!value)
        return;
    UnkPtrListNode* node = static_cast<UnkPtrListNode*>(self->allocator->Allocate(0x10, 8, self->flags));
    if (!node)
        return;
    node->value = value;
    node->next = nullptr;
    if (self->count == 0) {
        self->head = node;
        self->tail = node;
        self->count = 1;
    } else {
        node->next = self->head;
        self->head = node;
        ++self->count;
    }
}
