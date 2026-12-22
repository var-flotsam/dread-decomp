// Unit 2524 (no reliable name): sets the id of a table of frame-timed slots, resizes it and
// rescales its total time by the new count. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/UnkTU0.h"
#include "types.h"

// A count followed by inline slot storage, each slot a growable array of pointers.
struct UnkSlotList_d8b888 {
    using Slot = base::global::CRntVector<void*>;

    u32 count;       // 0x0
    u8 storage[1];   // 0x4, inline slots

    Slot* Items() { return reinterpret_cast<Slot*>(storage); }

    void Resize(u32 n) {
        if (count < n) {
            for (u32 i = count; i < n; ++i)
                new (&Items()[i]) Slot(0xf);
        } else if (count > n) {
            for (u64 i = n; i < count; ++i)
                Items()[i].Free();
        }
        count = n;
    }
};

struct UnkSlotTable_d8b888 {
    u32 id;                              // 0x0
    f32 total_time;                      // 0x4
    base::global::CRntVector<void*> all; // 0x8
    UnkSlotList_d8b888 slots;            // 0x30
};

f32 fn_7100080e30(char* p0);

void fn_7100d8b888(UnkSlotTable_d8b888* self, u32 id, u32 n) {
    self->id = id;
    self->slots.Resize(n);
    self->total_time = fn_7100080e30(reinterpret_cast<char*>(g_unk_7101d47328)) * static_cast<f32>(n);
}
