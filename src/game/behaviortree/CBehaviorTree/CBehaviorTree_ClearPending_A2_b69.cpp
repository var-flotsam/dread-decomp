// behaviortree::CBehaviorTree's unit (the name from reflection): clears the list of pending entries (the list of
// src/game/behaviortree/CBehaviorTree/fn_71003aad48.cpp): each entry's node is told fn_7100394b30(node, 0, 7),
// then every entry is freed through the allocator (vtable slot 0x48) and the list is emptied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

struct UnkBehaviorNode_A2_b69;

struct UnkPendingEntry_A2_b69 {
    void* vtable;
    u32 state;
    UnkBehaviorNode_A2_b69* key;     // +0x10
    UnkPendingEntry_A2_b69* next;    // +0x18
};

struct UnkPendingList_A2_b69 {
    u8 pad_0x0[0x20];
    u32 count;                       // +0x20
    UnkPendingEntry_A2_b69* head;    // +0x28
    UnkPendingEntry_A2_b69* tail;    // +0x30
    base::IAllocator* allocator;   // +0x38
};

void fn_71003aaad0(UnkPendingList_A2_b69* self) {
    if (self->head) {
        for (UnkPendingEntry_A2_b69* e = self->head; e; e = e->next)
            if (e->key)
                CBehavior_AdvanceStatus(e->key, 0.0f, 7);
        for (UnkPendingEntry_A2_b69* e = self->head; e;) {
            UnkPendingEntry_A2_b69* next = e->next;
            self->allocator->Free(e);
            e = next;
        }
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
}
