// From unit 2739 of tools/tu_map.py (no reflected class): flushes the queue of items at +0xc8 (a
// counted singly linked list with its allocator), handing each item to fn_71011a91c4 without
// deferring, frees the nodes, clears the list and finishes with fn_71011a9980.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkModelQueueNode.h"
#include "game/UnkTU2739.h"
#include "types.h"

struct UnkStruct_71011a91c4;
struct UnkModelManager;

struct UnkQueueOwner;

struct UnkQueueOwner {
    u8 pad_0x0[0xc8];
    u32 count;
    UnkModelQueueNode* head;
    UnkModelQueueNode* tail;
    base::IAllocator* allocator;
};

void fn_71011aa820(UnkQueueOwner* self) {
    if (self->head) {
        for (UnkModelQueueNode* n = self->head; n; n = n->next)
            fn_71011a91c4(reinterpret_cast<UnkModelManager*>(self), n->item, 0);
        for (UnkModelQueueNode* n = self->head; n;) {
            UnkModelQueueNode* next = n->next;
            self->allocator->Free(n);
            n = next;
        }
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
    fn_71011a9980(self);
}
