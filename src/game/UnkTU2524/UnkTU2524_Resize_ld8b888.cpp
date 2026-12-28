// Unit 2524 (no reliable name): sets the id of a table of frame-timed slots, resizes the table and rescales its
// total time by the new number of slots.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU0.h"
#include "game/UnkTU58.h"
#include "types.h"

using base::global::CRntVector;

// A count followed by the slots in place, each a growable array of pointers.
struct UnkSlotList_ld8b888 {
    using Slot = CRntVector<void*>;

    u32 count;
    u8 storage[1];  // Slot entries, 4-byte aligned

    Slot* Items() { return reinterpret_cast<Slot*>(storage); }

    // Frees the slots past the new count, or adds empty ones up to it.
    void Resize(u32 n) {
        if (n <= count) {
            for (u32 i = n; i < count; ++i)
                Items()[i].Free();
        } else {
            for (u32 i = count; i < n; ++i)
                new (&Items()[i]) Slot(0xf);
        }
        count = n;
    }
};

struct UnkSlotTable_ld8b888 {
    u32 id;
    f32 total_time;
    u8 all[0x28];               // 0x8: one more array of pointers
    UnkSlotList_ld8b888 slots;  // 0x30
};
static_assert(__builtin_offsetof(UnkSlotTable_ld8b888, slots) == 0x30, "layout");

void fn_7100d8b888(UnkSlotTable_ld8b888* self, u32 id, u32 count) {
    self->id = id;
    self->slots.Resize(count);
    self->total_time = fn_7100080e30(g_unk_7101d47328) * static_cast<f32>(count);
}
