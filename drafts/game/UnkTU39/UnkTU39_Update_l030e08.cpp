// UnkTU39 (unit 39): counts down the timed values of a list, removing the ones whose time ran out,
// and reports the list's last value when it changed. Names and layouts are placeholders.
#include "base/UnkVtableList.h"
#include "base/global/CStrId.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;

struct UnkTimedValue_l030e08 {
    CStrId id;                     // 0x0
    f32 value;                     // 0x8
    f32 timer;                     // 0xc
    UnkTimedValue_l030e08* next;  // 0x10
};

struct UnkTimedValues_l030e08 {
    base::UnkVtableList<UnkTimedValue_l030e08> list;  // 0x0
    u8 listener[0x8];                                 // 0x30
};
static_assert(__builtin_offsetof(UnkTimedValues_l030e08, listener) == 0x30, "UnkTimedValues_l030e08 layout");

// The last value in the list, zero when it is empty.
static inline f32 LastValue(UnkTimedValues_l030e08* self) {
    return self->list.count ? self->list.tail->value : 0.0f;
}

// Unlinks `entry` and destroys it; returns the entry after it (null when it is not in the list).
static inline UnkTimedValue_l030e08* Remove(base::UnkVtableList<UnkTimedValue_l030e08>* list,
                                            UnkTimedValue_l030e08* entry) {
    UnkTimedValue_l030e08* last = nullptr;
    UnkTimedValue_l030e08* it = list->head;
    while (it) {
        UnkTimedValue_l030e08* prev = last;
        last = it;
        it = it->next;
        if (last != entry)
            continue;
        if (prev)
            prev->next = it;
        else
            list->head = it;
        if (prev && list->tail == entry)
            list->tail = prev;
        if (--list->count == 0) {
            list->head = nullptr;
            list->tail = nullptr;
        }
        entry->id.Reset();
        list->allocator->Free(entry);
        break;
    }
    return it;
}

void fn_7100030e08(UnkTimedValues_l030e08* self, f32 dt) {
    f32 before = LastValue(self);
    UnkTimedValue_l030e08* entry = self->list.head;
    while (entry) {
        // A negative timer never runs out.
        if (entry->timer >= 0.0f && (entry->timer -= dt) <= 0.0f)
            entry = Remove(&self->list, entry);
        else
            entry = entry->next;
    }
    f32 after = LastValue(self);
    if (after != before)
        fn_710003152c(self->listener, &after);
}
