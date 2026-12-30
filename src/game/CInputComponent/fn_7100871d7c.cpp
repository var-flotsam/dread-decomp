// From the CInputComponent unit: clears the component's input state: the pair at +0x9e0, the word at
// +0x3c of each listener in the list at +0xab0, and the five flags at +0xb04 when any is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/LinkedList.h"
#include "game/CInputComponent.h"
#include "types.h"

struct UnkInputListener {
    u8 pad_0x0[0x3c];
    u32 field_0x3c;
};

struct UnkInputComponentState {
    u8 pad_0x0[0x9e0];
    u64 field_0x9e0;
    u32 field_0x9e8;
    u8 pad_0x9ec[0xb4];
    base::LinkedList<UnkInputListener*> listeners;  // 0xaa0
    u8 pad_0xad0[0x34];
    bool flags[5];  // 0xb04
};
static_assert(__builtin_offsetof(UnkInputComponentState, flags) == 0xb04, "UnkInputComponentState layout");

void fn_7100871d7c(UnkInputComponentState* self) {
    auto* node = self->listeners.first;
    self->field_0x9e8 = 0;
    self->field_0x9e0 = 0;
    for (; node; node = node->next)
        node->value->field_0x3c = 0;
    if (self->flags[0] || self->flags[4] || self->flags[3] || self->flags[1] || self->flags[2]) {
        // The five flags are cleared together.
        for (bool& flag : self->flags)
            flag = false;
    }
}

// An identical copy (fn_71008721e4).
void fn_71008721e4(UnkInputComponentState* self) {
    auto* node = self->listeners.first;
    self->field_0x9e8 = 0;
    self->field_0x9e0 = 0;
    for (; node; node = node->next)
        node->value->field_0x3c = 0;
    if (self->flags[0] || self->flags[4] || self->flags[3] || self->flags[1] || self->flags[2]) {
        // All five flags are cleared together.
        for (u32 i = 0; i < 5; ++i)
            self->flags[i] = false;
    }
}

// Adds `listener` to the end of the list unless it is there already; says whether it was added.
bool fn_7100872860(UnkInputComponentState* self, UnkInputListener* listener) {
    for (auto* node = self->listeners.first; node; node = node->next) {
        if (node->value == listener)
            return false;
    }
    self->listeners.PushBack(listener);
    return true;
}
