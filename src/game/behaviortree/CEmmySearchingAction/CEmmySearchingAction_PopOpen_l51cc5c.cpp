// behaviortree::CEmmySearchingAction's unit: pops the best node (lowest cost + estimate) off the
// search's open list, a heap at the start of the search.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <new>

#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkSearch_b0068;

struct UnkSearchNode_l51cc5c {
    void* vtable;
    void* item;   // 0x8
    void* owner;  // 0x10
    f32 cost;      // 0x18
    f32 estimate;  // 0x1c
    UnkSearchNode_l51cc5c* next;  // 0x20
};

struct UnkCostsMore_l51cc5c {
    bool operator()(const UnkSearchNode_l51cc5c* a, const UnkSearchNode_l51cc5c* b) const {
        return a->cost + a->estimate > b->cost + b->estimate;
    }
};

// The open list: a count with the node pointers behind it, unaligned.
typedef base::UnkCountedArray<UnkSearchNode_l51cc5c*, 100> UnkSearchOpenList_l51cc5c;

inline void Resize(UnkSearchOpenList_l51cc5c& list, u32 count) {
    const u32 old = list.count;
    for (u32 i = old; i < count; ++i)
        new (&list.begin()[i]) UnkSearchNode_l51cc5c*();
    list.count = count;
}

void fn_710051cc5c(UnkSearch_b0068* self) {
    UnkSearchOpenList_l51cc5c& open = *reinterpret_cast<UnkSearchOpenList_l51cc5c*>(self);
    std::pop_heap(open.begin(), open.end(), UnkCostsMore_l51cc5c());
    Resize(open, open.count - 1);
}
