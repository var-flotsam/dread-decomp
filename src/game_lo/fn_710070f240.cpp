// Removes the first node holding `value` from the singly linked list at +0x8 (count, head,
// tail, allocator), clearing head and tail when it becomes empty, and frees the node; the same
// shape as fn_7100872908 for another owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkU32Node.h"
#include "base/global/CRntVector.h"
#include "types.h"
#include "base/UnkVtableList.h"

struct UnkOwner_710070f240 : base::UnkVtableList<UnkU32Node> {};

void fn_710070f240(UnkOwner_710070f240* self, u32 value) {
    UnkU32Node* node = self->head;
    for (; node; node = node->next) {
        if (node->value == value)
            break;
    }
    if (!node)
        return;
    UnkU32Node* prev = nullptr;
    UnkU32Node* cur = self->head;
    UnkU32Node* next;
    UnkU32Node* last = nullptr;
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
