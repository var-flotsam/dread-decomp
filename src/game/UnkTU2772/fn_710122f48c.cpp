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

static inline UnkAtkQueued* FromLink(UnkAtkListNode* link) {
    return reinterpret_cast<UnkAtkQueued*>(reinterpret_cast<char*>(link) - __builtin_offsetof(UnkAtkQueued, link));
}

// The node an iterator is at, as the member of its owner.
static inline UnkAtkListNode* NodeAt(UnkAtkListNode* it) {
    return &FromLink(it)->link;
}

// Walks back from the end of the list to the place behind the last owner whose priority is not above the
// item's; `it` is left there.
static inline UnkAtkListNode* FindPlace(UnkAtkQueue* queue, UnkAtkQueued* item, UnkAtkListNode*& it) {
    it = &queue->head;
    const s32 priority = item->priority;
    while (NodeAt(it) != queue->head.next) {
        if (FromLink(it->prev)->priority <= priority)
            break;
        it = NodeAt(it)->prev;
    }
    return NodeAt(it);
}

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
    UnkAtkListNode* it;
    UnkAtkListNode* place = FindPlace(queue, item, it);
    UnkAtkListNode* last = node->prev;
    node->prev = it->prev;
    last->next = place;
    place->prev->next = node;
    place->prev = last;
}
