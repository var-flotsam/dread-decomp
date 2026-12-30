// CSamusAirMovementState::CParams's unit (tools/tu_map.py unit 1455): a target visitor that keeps up to two
// targets in a fixed list at +0x8 (a count, then the records). Results: 1 added, 2 full, 3 added and now
// full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAimComponent.h"
#include "game/UnkVisitResult_b0040.h"
#include "types.h"

#include <new>

// A fixed-capacity list: a count, then room for N elements.
template <typename T, int N>
struct UnkFixedList_l98dd2c {
    u32 count;
    u8 storage[N * sizeof(T)];

    T* begin() { return reinterpret_cast<T*>(storage); }
};

struct UnkTargetPair_l98dd2c {
    void* vtable;
    UnkFixedList_l98dd2c<UnkAimTarget, 2> targets;  // 0x8
};

UnkVisitResult_b0040 fn_710098dd2c(UnkTargetPair_l98dd2c* self, const UnkAimTarget& target) {
    s32 free = 2 - self->targets.count;
    if (free > 0) {
        new (&self->targets.begin()[self->targets.count]) UnkAimTarget(target);
        ++self->targets.count;
        UnkVisitResult_b0040 result(1);
        if (free == 1)
            result.value |= 2;
        return result;
    }
    return 2;
}
