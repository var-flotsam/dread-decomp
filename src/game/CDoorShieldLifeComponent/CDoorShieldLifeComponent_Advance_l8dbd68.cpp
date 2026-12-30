// CDoorShieldLifeComponent unit: appends a copy of a 0x48-byte record (copied by fn_7100331c7c) to a fixed list
// of one. Result code: 1 added, 2 full, 3 added and now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTargetArray_l9f0c34.h"
#include "types.h"

#include <new>

struct UnkSlot_l8dbd68;

struct UnkSlotResult_l8dbd68 {
    s32 status;
    UnkSlotResult_l8dbd68(s32 s) : status(s) {}
    UnkSlotResult_l8dbd68(const UnkSlotResult_l8dbd68& o) : status(o.status) {}
};

struct UnkSlotList_l8dbd68 {
    u32 count;
    u8 storage[1 * sizeof(UnkTarget_l9f0c34)];

    UnkTarget_l9f0c34* begin() { return reinterpret_cast<UnkTarget_l9f0c34*>(storage); }
};

struct UnkSlotArray_l8dbd68 {
    u8 pad_0x0[0x8];
    UnkSlotList_l8dbd68 list;
};

UnkSlotResult_l8dbd68 fn_71008dbd68(UnkSlotArray_l8dbd68* self, const UnkSlot_l8dbd68& slot) {
    s32 room = 1 - self->list.count;
    if (room > 0) {
        new (&self->list.begin()[self->list.count]) UnkTarget_l9f0c34(reinterpret_cast<const UnkTarget_l9f0c34&>(slot));
        ++self->list.count;
        UnkSlotResult_l8dbd68 result(1);
        if (room == 1)
            result.status |= 2;
        return result;
    }
    return UnkSlotResult_l8dbd68(2);
}
