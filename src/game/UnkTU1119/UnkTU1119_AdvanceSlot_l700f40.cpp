// Unit 1119: appends a copy of a 0x48-byte record (copied by fn_7100331c7c) to a fixed list of ten and reports
// whether it was the last free slot. Result code: 1 added, 2 full, 3 added and now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityShinespark.h"
#include "types.h"

#include <new>

struct UnkSlot_l700f40 {
    u8 bytes[0x48];
    UnkSlot_l700f40(const UnkSlot_l700f40& other) { fn_7100331c7c(this, &other); }
};

struct UnkSlotResult_l700f40 {
    u32 state;
    UnkSlotResult_l700f40(u32 s) : state(s) {}
    UnkSlotResult_l700f40(const UnkSlotResult_l700f40& o) : state(o.state) {}
};

struct UnkSlotPool_l700f40 {
    u32 next;
    UnkSlot_l700f40 slots[10];

    UnkSlotResult_l700f40 Add(const UnkSlot_l700f40& slot) {
        s32 remaining = 10 - next;
        if (remaining < 1)
            return UnkSlotResult_l700f40(2);
        new (&slots[next]) UnkSlot_l700f40(slot);
        ++next;
        return UnkSlotResult_l700f40(remaining == 1 ? 3 : 1);
    }
};

struct UnkSlots_l700f40 {
    u8 pad_0x0[8];
    UnkSlotPool_l700f40 pool;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkSlotResult_l700f40 fn_7100700f40(UnkSlots_l700f40* self, const UnkSlot_l700f40& slot) {
    return self->pool.Add(slot);
}
