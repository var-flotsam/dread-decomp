// Unit 356 (navmesh query state): takes the cheapest node off the open list, a binary heap on the estimated
// total cost (src/game/navmesh/UnkNavMeshQueryState.cpp pushes onto it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <new>

#include "base/UnkCountedArray.h"
#include "types.h"

// A search node: only the two costs the heap orders by.
struct UnkNavOpenNode_l281838 {
    u8 pad_0x0[0x114];
    f32 cost;      // 0x114: the cost so far
    f32 estimate;  // 0x118: the estimate to the goal

    f32 Total() const { return cost + estimate; }
};

typedef base::UnkCountedArray<UnkNavOpenNode_l281838*, 1200> UnkNavOpenList_l281838;

static inline void Resize(UnkNavOpenList_l281838& list, u32 count) {
    const u32 old = list.count;
    for (u32 i = old; i < count; ++i)
        new (&list.begin()[i]) UnkNavOpenNode_l281838*();
    list.count = count;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100281838(UnkNavOpenList_l281838* open) {
    // A min-heap on the total, ties going to the larger cost so far.
    auto greater = [](const UnkNavOpenNode_l281838* a, const UnkNavOpenNode_l281838* b) {
        f32 totalA = a->Total();
        f32 totalB = b->Total();
        return totalA > totalB || (totalA == totalB && a->cost < b->cost);
    };
    std::pop_heap(open->begin(), open->end(), greater);
    Resize(*open, open->count - 1);
}
