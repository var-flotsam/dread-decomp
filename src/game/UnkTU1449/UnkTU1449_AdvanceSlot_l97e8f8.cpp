// Unit 1449: appends a copy of a 0x48-byte record (copied by fn_7100331c7c) to a fixed list of four. Result code:
// 1 added, 2 full, 3 added and now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTargetArray_l9f0c34.h"
#include "types.h"

#include <new>

struct UnkSlot_l97e8f8;

struct UnkStatus_l97e8f8 {
    u32 value;
    UnkStatus_l97e8f8(u32 v) : value(v) {}
    UnkStatus_l97e8f8(const UnkStatus_l97e8f8& o) : value(o.value) {}
};

struct UnkSlotList_l97e8f8 {
    u32 used;
    UnkTarget_l9f0c34 slots[4];

    UnkStatus_l97e8f8 Add(const UnkTarget_l9f0c34& slot) {
        s32 remaining = 4 - used;
        if (remaining < 1)
            return UnkStatus_l97e8f8(2);
        new (&slots[used]) UnkTarget_l9f0c34(slot);
        ++used;
        return UnkStatus_l97e8f8(remaining == 1 ? 3 : 1);
    }
};

struct UnkSlotTable_l97e8f8 {
    u8 pad_0x0[8];
    UnkSlotList_l97e8f8 list;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkStatus_l97e8f8 fn_710097e8f8(UnkSlotTable_l97e8f8* self, const UnkSlot_l97e8f8& slot) {
    return self->list.Add(reinterpret_cast<const UnkTarget_l9f0c34&>(slot));
}
