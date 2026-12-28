// Unit 270: takes the pool entries that stand for one object out of the pool, or every entry when the object is
// null (which only unlinks them and empties the table of used entries).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEntryPool270.h"

// Takes the entry out of its kind's table when it is one of the pool's own.
inline void RemoveOwnFromKind_l1ebb78(UnkEntryPool270* self, UnkEntryPoolItem270* entry) {
    if (entry == nullptr)
        return;
    if ((entry < self->entries) | (entry >= self->entries + UnkEntryPool270::kSize))
        return;
    self->RemoveFromKind(entry);
}

void fn_71001ebb78(UnkEntryPool270* self, void* object) {
    if (self->disabled != 0)
        return;
    self->changed = true;
    if (object != nullptr && self->slotCount != 0) {
        for (u32 i = 0; i < self->slotCount;) {
            UnkEntryPoolItem270* entry = self->slots[i];
            if (entry->object == object) {
                RemoveOwnFromKind_l1ebb78(self, entry);
                self->RemoveFromSlots(entry);
            } else {
                ++i;
            }
        }
    } else {
        for (u64 i = 0; i < self->slotCount; ++i) {
            UnkEntryPoolItem270* entry = self->slots[i];
            entry->slot = -1;
            entry->kindSlot = -1;
        }
        self->slotCount = 0;
        self->seenCount = 0;
        self->countA = 0;
    }
}
