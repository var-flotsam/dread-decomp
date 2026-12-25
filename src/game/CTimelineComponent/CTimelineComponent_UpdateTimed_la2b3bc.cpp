// CTimelineComponent's unit: counts the delayed additions down, applies the ones that are due and drops
// them, and those whose id has no resource entry, from the timed list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

void fn_7100a2b3bc(UnkTimelineComponent* self, f32 dt) {
    UnkTimedEntry* entry = self->timed_head;
    while (entry) {
        entry->delay -= dt;
        bool found = fn_7100a2c13c(self, &entry->item.key) != nullptr;
        if (entry->delay <= 0.0f || !found) {
            if (found) {
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(self, &entry->item.key, &mask.id, false, -1.0f);
            }
            // Unlink the entry, found again from the head.
            UnkTimedEntry* prev = nullptr;
            UnkTimedEntry* cur = self->timed_head;
            UnkTimedEntry* next;
            UnkTimedEntry* last = nullptr;
            for (;;) {
                if (!cur)
                    return;
                prev = last;
                next = cur->next;
                if (cur == entry)
                    break;
                last = cur;
                cur = next;
            }
            if (prev) {
                prev->next = next;
                if (self->timed_tail == entry)
                    self->timed_tail = prev;
            } else {
                self->timed_head = next;
            }
            if (--self->timed_count == 0) {
                self->timed_head = nullptr;
                self->timed_tail = nullptr;
            }
            self->timed_allocator->Free(entry);
            entry = next;
        } else {
            entry = entry->next;
        }
    }
}
