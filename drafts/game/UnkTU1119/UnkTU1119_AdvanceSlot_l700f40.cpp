// Unit 1119: takes the next of ten 0x48-byte slots (initialising it) and reports whether it was the last.
// Names and layouts are placeholders.
#include "types.h"

void fn_7100331c7c(void* self);

struct UnkSlot_l700f40 {
    u8 pad_0x0[0x48];
};

struct UnkSlotResult_l700f40 {
    u32 state;
    UnkSlotResult_l700f40(u32 s) : state(s) {}
    UnkSlotResult_l700f40(const UnkSlotResult_l700f40& o) : state(o.state) {}
};

struct UnkSlotPool_l700f40 {
    u32 next;
    UnkSlot_l700f40 slots[10];

    UnkSlotResult_l700f40 Take() {
        s32 remaining = 10 - next;
        if (remaining < 1)
            return UnkSlotResult_l700f40(2);
        fn_7100331c7c(&slots[next]);
        ++next;
        return UnkSlotResult_l700f40(remaining == 1 ? 3 : 1);
    }
};

struct UnkSlots_l700f40 {
    u8 pad_0x0[8];
    UnkSlotPool_l700f40 pool;
};

UnkSlotResult_l700f40 fn_7100700f40(UnkSlots_l700f40* self) {
    return self->pool.Take();
}
