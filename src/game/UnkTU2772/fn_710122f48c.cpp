// nn::atk unit: moves an item's list node into a priority-ordered intrusive list (scanned from the back).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkListNode.h"
#include "types.h"

struct UnkAtkQueued {
    u8 pad_0x000[0x204];
    s32 priority;
    u8 pad_0x208[0x288 - 0x208];
    UnkAtkListNode link;
};

struct UnkAtkQueue {
    u8 pad_0x0[8];
    UnkAtkListNode head;
};

static inline s32 PriorityOf(UnkAtkListNode* link) {
    return reinterpret_cast<UnkAtkQueued*>(reinterpret_cast<char*>(link) - __builtin_offsetof(UnkAtkQueued, link))->priority;
}

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_710122f48c(UnkAtkQueue* queue, UnkAtkQueued* item) {
    UnkAtkListNode* head = &queue->head;
    UnkAtkListNode* node = &item->link;
    if (head != node) {
        UnkAtkListNode* next = node->next;
        UnkAtkListNode* self = next->prev;
        node->prev->next = next;
        next->prev = node->prev;
        self->next = node;
        node->prev = self;
    }
    UnkAtkListNode* pos = head;
    UnkAtkListNode* front = head->next;
    if (front != head) {
        while (pos != front && PriorityOf(pos->prev) > item->priority)
            pos = pos->prev;
    }
    UnkAtkListNode* old = node->prev;
    UnkAtkListNode* before = pos->prev;
    node->prev = before;
    old->next = pos;
    pos->prev->next = node;
    pos->prev = old;
}
