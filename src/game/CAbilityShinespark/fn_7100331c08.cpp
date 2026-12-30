// CAbilityShinespark's unit (tools/tu_map.py unit 433): adds a target record to an eight-record list.
// Results: 1 added, 2 full, 3 added and now full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAimComponent.h"
#include "game/UnkVisitResult_b0040.h"
#include "types.h"

#include <new>

// A fixed-capacity list: a count, then room for N elements.
template <typename T, int N>
struct alignas(8) UnkFixedList_l331c08 {
    u32 count;
    u8 storage[N * sizeof(T)];

    T* begin() { return reinterpret_cast<T*>(storage); }
};

struct UnkTargetList_l331c08 {
    void* vtable;
    UnkFixedList_l331c08<UnkAimTarget, 8> targets;  // 0x8
};

UnkVisitResult_b0040 fn_7100331c08(UnkTargetList_l331c08* self, const UnkAimTarget& target) {
    s32 free = 8 - self->targets.count;
    if (free > 0) {
        new (&self->targets.begin()[self->targets.count]) UnkAimTarget(target);
        ++self->targets.count;
        UnkVisitResult_b0040 result(1);
        if (free == 1)
            result.value |= 2;
        return result;
    }
    return UnkVisitResult_b0040(2);
}
