// From the CInputComponent unit: clears the component's input state: the pair at +0x9e0, the word at
// +0x3c of each listener in the list at +0xab0, and the five flags at +0xb04 when any is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CInputComponent.h"
#include "types.h"

struct UnkInputListener {
    u8 pad_0x0[0x3c];
    u32 field_0x3c;
};

struct UnkInputListenerNode {
    UnkInputListener* listener;
    UnkInputListenerNode* next;
};

struct UnkInputComponentState {
    u8 pad_0x0[0x9e0];
    u64 field_0x9e0;
    u32 field_0x9e8;
    u8 pad_0x9ec[0xbc];
    union {
        u32 listener_count;  // 0xaa8; a union member, so it is reread after the node stores
    };
    UnkInputListenerNode* listeners;  // 0xab0
    UnkInputListenerNode* last;       // 0xab8
    base::IAllocator* allocator;    // 0xac0
    u32 alloc_flags;                  // 0xac8
    u8 pad_0xacc[0x38];
    bool flags[5];  // 0xb04
};
static_assert(__builtin_offsetof(UnkInputComponentState, flags) == 0xb04, "UnkInputComponentState layout");

void fn_7100871d7c(UnkInputComponentState* self) {
    UnkInputListenerNode* node = self->listeners;
    self->field_0x9e8 = 0;
    self->field_0x9e0 = 0;
    for (; node; node = node->next)
        node->listener->field_0x3c = 0;
    if (self->flags[0] || self->flags[4] || self->flags[3] || self->flags[1] || self->flags[2]) {
        // The five flags are cleared together.
        for (bool& flag : self->flags)
            flag = false;
    }
}

// An identical copy (fn_71008721e4).
void fn_71008721e4(UnkInputComponentState* self) {
    UnkInputListenerNode* node = self->listeners;
    self->field_0x9e8 = 0;
    self->field_0x9e0 = 0;
    for (; node; node = node->next)
        node->listener->field_0x3c = 0;
    if (self->flags[0] || self->flags[4] || self->flags[3] || self->flags[1] || self->flags[2]) {
        // All five flags are cleared together.
        for (u32 i = 0; i < 5; ++i)
            self->flags[i] = false;
    }
}

// Adds `listener` to the end of the list unless it is there already; says whether it was added.
// NON_MATCHING(functional): Control flow differ from the original (the original joins the two branches at one store of the count and lays the not-found return out first); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_7100872860(UnkInputComponentState* self, UnkInputListener* listener) {
    UnkInputListenerNode* node = self->listeners;
    for (;;) {
        if (!node) {
            node = static_cast<UnkInputListenerNode*>(
                self->allocator->Allocate(sizeof(UnkInputListenerNode), 8, self->alloc_flags));
            if (node) {
                node->listener = listener;
                node->next = nullptr;
                if (self->listener_count == 0) {
                    self->last = node;
                    self->listeners = node;
                    self->listener_count = 1;
                } else {
                    self->last->next = node;
                    node->next = nullptr;
                    self->last = node;
                    ++self->listener_count;
                }
            }
            return true;
        }
        if (node->listener == listener)
            break;
        node = node->next;
    }
    return false;
}
