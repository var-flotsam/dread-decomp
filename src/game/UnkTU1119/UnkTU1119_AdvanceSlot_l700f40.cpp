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
    u8 storage[10 * sizeof(UnkSlot_l700f40)];

    UnkSlot_l700f40* begin() { return reinterpret_cast<UnkSlot_l700f40*>(storage); }
};

struct UnkSlots_l700f40 {
    u8 pad_0x0[8];
    UnkSlotPool_l700f40 pool;
};

UnkSlotResult_l700f40 fn_7100700f40(UnkSlots_l700f40* self, const UnkSlot_l700f40& slot) {
    s32 remaining = 10 - self->pool.next;
    if (remaining > 0) {
        new (&self->pool.begin()[self->pool.next]) UnkSlot_l700f40(slot);
        ++self->pool.next;
        UnkSlotResult_l700f40 result(1);
        if (remaining == 1)
            result.state |= 2;
        return result;
    }
    return UnkSlotResult_l700f40(2);
}
