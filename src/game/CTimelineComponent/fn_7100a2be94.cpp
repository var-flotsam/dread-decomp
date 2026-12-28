// Whether an id is known to a keyed table: queued for addition, or already in the table.
// It first initialises the mask of all timeline layers, which it doesn't use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

// The queued addition with the key, or the end of the queue.
static inline UnkPendingAdd* FindPending(base::global::CRntVector<UnkPendingAdd>& list, u64 key) {
    for (u32 i = 0; i < list.count; ++i)
        if (list.data[i].key == key)
            return &list.data[i];
    return &list.data[list.count];
}
static inline UnkPendingAdd* EndPending(base::global::CRntVector<UnkPendingAdd>& list) { return &list.data[list.count]; }

bool fn_7100a2be94(UnkTimelineComponent* self, const u64* id) {
    u64 key = *id;
    base::global::timeline::AllLayers();
    UnkPendingAdd* p = FindPending(self->pending_add, key);
    if (p == EndPending(self->pending_add)) {
        UnkTableEntry* it = self->table.Find(*id);
        if (it == self->table.End())
            return false;
    }
    return true;
}
