// CDoorShieldLifeComponent unit: appends a copy of a 0x48-byte record (copied by fn_7100331c7c) to a fixed list
// of one. Result code: 1 added, 2 full, 3 added and now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityShinespark.h"
#include "types.h"

#include <new>

struct UnkSlot_l8dbd68 {
    u8 bytes[0x48];
    UnkSlot_l8dbd68(const UnkSlot_l8dbd68& other) { fn_7100331c7c(this, &other); }
};

struct UnkSlotResult_l8dbd68 {
    s32 status;
    UnkSlotResult_l8dbd68(s32 s) : status(s) {}
    UnkSlotResult_l8dbd68(const UnkSlotResult_l8dbd68& o) : status(o.status) {}
};

struct UnkSlotList_l8dbd68 {
    u32 count;
    UnkSlot_l8dbd68 slots[1];

    UnkSlotResult_l8dbd68 Add(const UnkSlot_l8dbd68& slot) {
        s32 room = 1 - count;
        if (room < 1)
            return UnkSlotResult_l8dbd68(2);
        new (&slots[count]) UnkSlot_l8dbd68(slot);
        ++count;
        return UnkSlotResult_l8dbd68(room == 1 ? 3 : 1);
    }
};

struct UnkSlotArray_l8dbd68 {
    u8 pad_0x0[0x8];
    UnkSlotList_l8dbd68 list;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkSlotResult_l8dbd68 fn_71008dbd68(UnkSlotArray_l8dbd68* self, const UnkSlot_l8dbd68& slot) {
    return self->list.Add(slot);
}
