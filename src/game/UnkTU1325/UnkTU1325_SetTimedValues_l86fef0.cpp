// UnkTU1325: resets (or adds) the timed entry of a key, starts its timer, copies a list of values into
// it and sets its two flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkKeyedList_710086f9e0.h"
#include "types.h"
#include "base/global/CStrId.h"
#include "game/UnkTU1325.h"

using base::global::CStrId;

// Replaces the values with a copy of `other`'s.
static inline void Assign(UnkInputValueList_l872690* self, const UnkInputValueList_l872690& other) {
    if (self == &other)
        return;
    Clear(self);
    for (UnkInputValueList_l872690::Node* n = other.head; n; n = n->next)
        self->PushBack(n->value);
}

struct UnkEntryNode_l86fef0 : UnkKeyedList_710086f9e0 {
    UnkEntryNode_l86fef0* next;  // 0x48
};

struct UnkEntryList_l86fef0 {
    u8 pad_0x0[0x10];
    UnkEntryNode_l86fef0* head;  // 0x10
    UnkEntryNode_l86fef0* tail;  // 0x18
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710086fef0(void* block, void* arg, UnkInputValueList_l872690 values, bool b, bool a, f32 dt) {
    UnkEntryList_l86fef0* self = static_cast<UnkEntryList_l86fef0*>(block);
    const CStrId& id = *static_cast<const CStrId*>(arg);
    UnkEntryNode_l86fef0* node = self->head;
    for (; node; node = node->next) {
        if (node->key == id)
            break;
    }
    if (node) {
        node->Reset();
    } else {
        {
            UnkKeyedList_710086f9e0 entry(id);
            entry.field_0x8 = -1.0f;
            fn_710086f9e0(reinterpret_cast<UnkTimedList_b0169*>(self), reinterpret_cast<UnkTimedEntry_b0169*>(&entry));
        }
        node = self->tail;
        if (!node)
            return;
    }
    node->field_0x8 = dt;
    Assign(&node->field_0x10, values);
    node->field_0x40 = a;
    node->field_0x41 = b;
}
