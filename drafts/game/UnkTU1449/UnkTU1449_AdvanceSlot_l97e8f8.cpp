// Unit 1449: fills the next free slot of a four-slot table and reports whether more room is left.
// Names and layouts are placeholders.
#include "types.h"

void fn_7100331c7c(void* self);

struct UnkSlot_l97e8f8 {
    u32 words[18];
};

struct UnkSlotList_l97e8f8 {
    u32 used;
    UnkSlot_l97e8f8 slots[4];
};

struct UnkSlotTable_l97e8f8 {
    u8 pad_0x0[8];
    UnkSlotList_l97e8f8 list;
};

struct UnkStatus_l97e8f8 {
    u32 value;
    UnkStatus_l97e8f8(u32 v) : value(v) {}
    UnkStatus_l97e8f8(const UnkStatus_l97e8f8& o) : value(o.value) {}
};

UnkStatus_l97e8f8 fn_710097e8f8(UnkSlotTable_l97e8f8* self) {
    int remaining = 4 - self->list.used;
    if (remaining < 1)
        return UnkStatus_l97e8f8(2);
    fn_7100331c7c(&self->list.slots[self->list.used]);
    self->list.used++;
    return UnkStatus_l97e8f8(remaining == 1 ? 3 : 1);
}
