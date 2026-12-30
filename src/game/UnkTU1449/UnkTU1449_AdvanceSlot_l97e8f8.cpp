// Unit 1449: appends a copy of a 0x48-byte record (copied by fn_7100331c7c) to a fixed list of four. Result code:
// 1 added, 2 full, 3 added and now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityShinespark.h"
#include "types.h"

#include <new>

struct UnkSlot_l97e8f8 {
    u8 bytes[0x48];
    UnkSlot_l97e8f8(const UnkSlot_l97e8f8& other) { fn_7100331c7c(this, &other); }
};

struct UnkStatus_l97e8f8 {
    u32 value;
    UnkStatus_l97e8f8(u32 v) : value(v) {}
    UnkStatus_l97e8f8(const UnkStatus_l97e8f8& o) : value(o.value) {}
};

struct UnkSlotList_l97e8f8 {
    u32 used;
    u8 storage[4 * sizeof(UnkSlot_l97e8f8)];

    UnkSlot_l97e8f8* begin() { return reinterpret_cast<UnkSlot_l97e8f8*>(storage); }
};

struct UnkSlotTable_l97e8f8 {
    u8 pad_0x0[8];
    UnkSlotList_l97e8f8 list;
};

UnkStatus_l97e8f8 fn_710097e8f8(UnkSlotTable_l97e8f8* self, const UnkSlot_l97e8f8& slot) {
    s32 remaining = 4 - self->list.used;
    if (remaining > 0) {
        new (&self->list.begin()[self->list.used]) UnkSlot_l97e8f8(slot);
        ++self->list.used;
        UnkStatus_l97e8f8 result(1);
        if (remaining == 1)
            result.value |= 2;
        return result;
    }
    return UnkStatus_l97e8f8(2);
}
