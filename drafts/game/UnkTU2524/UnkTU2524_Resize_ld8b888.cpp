// Unit 2524 (no reliable name): sets the id and resizes a table of frame-timed slots, then
// rescales its total time by the new count. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/UnkTU0.h"
#include "types.h"

struct UnkSlotTable_d8b888 {
    u32 id;                                    // 0x0
    f32 total_time;                            // 0x4
    base::global::CRntVector<void*> all;       // 0x8
    u32 slot_count;                            // 0x30
    base::global::CRntVector<void*> slots[1];  // 0x34, inline
} __attribute__((packed, aligned(4)));

f32 fn_7100080e30(char* p0);

void fn_7100d8b888(UnkSlotTable_d8b888* self, u32 id, u32 n) {
    self->id = id;
    u32 count = self->slot_count;
    if (count < n) {
        base::global::CRntVector<void*>* slot = &self->slots[count];
        for (u32 i = count; i < n; ++i, ++slot)
            new (slot) base::global::CRntVector<void*>(0xf);
    } else if (count > n) {
        for (u64 i = n; i < self->slot_count; ++i)
            self->slots[i].Free();
    }
    self->slot_count = n;
    self->total_time = fn_7100080e30((char*)g_unk_7101d47328) * (f32)n;
}
