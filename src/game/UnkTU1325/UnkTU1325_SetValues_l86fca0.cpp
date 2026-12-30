// UnkTU1325: resets (or adds) the timed entry of a key, copies a list of flag values into it and sets
// its two flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"
#include "game/UnkFlagListS7.h"
#include "game/UnkKeyedList_710086f9e0.h"
#include "game/UnkTU1325.h"

using base::global::CStrId;
using unk_flag_list::UnkFlagList;
using unk_flag_list::UnkFlagListKey;

// Replaces the values with a copy of `other`'s.
static inline void Assign(UnkInputValueList_l872690* self, const UnkFlagList& other) {
    if (static_cast<const void*>(self) == &other)
        return;
    Clear(self);
    for (UnkFlagList::Node* n = other.head; n; n = n->next)
        self->PushBack(n->value);
}

struct UnkEntryNode_l86fca0 : UnkKeyedList_710086f9e0 {
    UnkEntryNode_l86fca0* next;  // 0x48
};

struct UnkInputBlock_l8724f8 {
    u8 pad_0x0[0x10];
    UnkEntryNode_l86fca0* head;  // 0x10
    UnkEntryNode_l86fca0* tail;  // 0x18
};

void fn_710086fca0(UnkInputBlock_l8724f8* self, UnkFlagListKey* key, UnkFlagList values, bool b, bool a) {
    const CStrId& id = *reinterpret_cast<const CStrId*>(key);
    UnkEntryNode_l86fca0* node = self->head;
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
    Assign(&node->field_0x10, values);
    node->field_0x40 = a;
    node->field_0x41 = b;
}
