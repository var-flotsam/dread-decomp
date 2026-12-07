// CDoorShieldLifeComponent unit: takes the next slot of a small 0x48-byte element array, returning a status.
// Names and layouts are placeholders.
#include "types.h"

void fn_7100331c7c(void* self);

struct UnkSlotResult {
    s32 status;
    UnkSlotResult(s32 s) : status(s) {}
    UnkSlotResult(const UnkSlotResult& o) : status(o.status) {}
};

struct UnkSlot {
    u32 count;
    u8 data[0x44];
};

struct UnkSlotArray {
    u8 pad_0x0[0x8];
    UnkSlot slots[1];
};

UnkSlotResult fn_71008dbd68(UnkSlotArray* self) {
    u32 used = self->slots[0].count;
    s32 room = 1 - used;
    if (room >= 1) {
        fn_7100331c7c(self->slots[used].data);
        self->slots[0].count++;
        return UnkSlotResult(used == 0 ? 3 : 1);
    }
    return UnkSlotResult(2);
}
