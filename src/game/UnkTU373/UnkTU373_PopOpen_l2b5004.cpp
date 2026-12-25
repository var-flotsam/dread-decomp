// Unit 373 (tools/tu_map.py): pops the best node (lowest cost + estimate, on a tie the one with the higher
// cost) off a search's open list, a heap of node pointers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <new>

#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkSearchNode_l2b5004 {
    u8 pad_0x0[0x10];
    f32 cost;      // 0x10
    f32 estimate;  // 0x14
};

// Whether `a` comes after `b`: it costs more in all or, on a tie, it is the one nearer the start.
inline bool ComesAfter_l2b5004(const UnkSearchNode_l2b5004* a, const UnkSearchNode_l2b5004* b) {
    const f32 total_a = a->cost + a->estimate;
    const f32 total_b = b->cost + b->estimate;
    return total_a > total_b || (total_a == total_b && a->cost < b->cost);
}

// The open list: a count with the node pointers behind it, unaligned.
typedef base::UnkCountedArray<UnkSearchNode_l2b5004*, 100> UnkSearchOpenList_l2b5004;

inline void Resize(UnkSearchOpenList_l2b5004& list, u32 count) {
    const u32 old = list.count;
    for (u32 i = old; i < count; ++i)
        new (&list.begin()[i]) UnkSearchNode_l2b5004*();
    list.count = count;
}

void fn_71002b5004(UnkSearchOpenList_l2b5004* open) {
    std::pop_heap(open->begin(), open->end(), ComesAfter_l2b5004);
    Resize(*open, open->count - 1);
}
