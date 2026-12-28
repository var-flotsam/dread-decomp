// Dropped-item manager's unit (2562): removes one 0x78-byte entry from the paired array of entries and
// 8-byte keys, shifting the later ones down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEntry_le2fa5c.h"
#include "game/UnkTU2562.h"
#include "types.h"

// The caller's names for the same dictionary and entry.
struct UnkDroppedItems;
struct UnkDroppedItem;

UnkDroppedItem* fn_7100e2f398(UnkDroppedItems* items, UnkDroppedItem* item) {
    UnkEntryArray_le2fa5c* self = reinterpret_cast<UnkEntryArray_le2fa5c*>(items);
    UnkEntry_le2fa5c* pos = reinterpret_cast<UnkEntry_le2fa5c*>(item);
    u32 index = static_cast<u32>(pos - self->values);
    self->values[index].pairs.~UnkIdPairs_le2fa5c();
    u32 last = self->count - 1;
    if (self->count >= 2 && index != last) {
        if (index < last) {
            UnkEntry_le2fa5c* cur = &self->values[index];
            u32 n = index;
            do {
                UnkEntry_le2fa5c* next = cur + 1;
                fn_7100e2f4bc(cur, next);
                next->pairs.~UnkIdPairs_le2fa5c();
                cur = next;
                ++n;
                last = self->count - 1;
            } while (n < last);
        }
        if (index < last) {
            UnkAliasWord_le2fa5c* keys = self->keys;
            u64 j = index;
            for (u32 i = index; i < last; ++i, ++j) {
                keys[j] = keys[j + 1];
                last = self->count - 1;
            }
        }
    }
    self->count = last;
    return reinterpret_cast<UnkDroppedItem*>(&self->values[index]);
}
