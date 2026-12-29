// UnkTU1325: resets (or adds) the timed entry of a key, starts its timer, copies a list of values into
// it and sets its two flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"
#include "game/UnkInputValueList_l872690.h"
#include "game/UnkTU1325.h"

using base::global::CStrId;

// Frees the nodes and leaves the list empty.
static inline void Clear(UnkInputValueList_l872690* self) {
    for (UnkInputValueList_l872690::Node* n = self->head; n;) {
        UnkInputValueList_l872690::Node* next = n->next;
        self->allocator->Free(n);
        n = next;
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
}

// Replaces the values with a copy of `other`'s.
static inline void Assign(UnkInputValueList_l872690* self, const UnkInputValueList_l872690& other) {
    if (self == &other)
        return;
    Clear(self);
    for (UnkInputValueList_l872690::Node* n = other.head; n; n = n->next)
        self->PushBack(n->value);
}

struct UnkEntry_l86fef0 {
    CStrId key;                // 0x0
    f32 timer;                 // 0x8
    // The list of values of a timed entry (its vtable is g_unk_7101a46040 + 2).
    UnkInputValueList_l872690 values;  // 0x10
    bool field_0x40;           // 0x40
    bool field_0x41;           // 0x41

    explicit UnkEntry_l86fef0(const CStrId& k) : key(k), field_0x40(false), field_0x41(false) {}

    // Back to an entry with no timer, no values and no flags.
    void Reset() {
        timer = -1.0f;
        Clear(&values);
        field_0x40 = false;
        field_0x41 = false;
    }
};

struct UnkEntryNode_l86fef0 : UnkEntry_l86fef0 {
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
            UnkEntry_l86fef0 entry(id);
            entry.timer = -1.0f;
            fn_710086f9e0(reinterpret_cast<UnkTimedList_b0169*>(self), reinterpret_cast<UnkTimedEntry_b0169*>(&entry));
        }
        node = self->tail;
        if (!node)
            return;
    }
    node->timer = dt;
    Assign(&node->values, values);
    node->field_0x40 = a;
    node->field_0x41 = b;
}
