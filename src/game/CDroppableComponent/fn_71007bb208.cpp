// CDroppableComponent unit (tools/tu_map.py, unit 1216): appends a copy of a 0x48-byte record (copied by
// fn_7100331c7c) to a fixed list of 32 (u32 count at +0x8, records from +0xc). Result code: 1 added, 2 full,
// 3 added and now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityShinespark.h"
#include "game/UnkVisitResult_b0040.h"
#include "types.h"

#include <new>

#pragma pack(push, 4)
struct UnkDropEntry_l7bb208 {
    u64 words[9];
    UnkDropEntry_l7bb208(const UnkDropEntry_l7bb208& other) { fn_7100331c7c(this, &other); }
};

struct UnkDropArray_l7bb208 {
    u32 count;
    UnkDropEntry_l7bb208 items[32];

    UnkVisitResult_b0040 Add(const UnkDropEntry_l7bb208& entry) {
        s32 free = (s32)(32 - count);
        if (free > 0) {
            new (&items[count]) UnkDropEntry_l7bb208(entry);
            ++count;
            return UnkVisitResult_b0040(free == 1 ? 3 : 1);
        }
        return UnkVisitResult_b0040(2);
    }
};

struct UnkDropList_l7bb208 {
    void* vtable;
    UnkDropArray_l7bb208 array;
};
#pragma pack(pop)
static_assert(sizeof(UnkDropEntry_l7bb208) == 0x48, "entry");

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
UnkVisitResult_b0040 fn_71007bb208(UnkDropList_l7bb208* self, const UnkDropEntry_l7bb208& entry) {
    return self->array.Add(entry);
}
