// behaviortree::CEmmySearchingAction's unit: pops the best node (lowest cost + estimate) off the
// search's open list, a heap at the start of the search. Names and layouts are placeholders.
#include <algorithm>
#include <new>

#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkSearch_b0068;

struct UnkSearchNode_b0068 {
    void* vtable;
    void* item;   // 0x8
    void* owner;  // 0x10
    f32 cost;      // 0x18
    f32 estimate;  // 0x1c
    UnkSearchNode_b0068* next;  // 0x20
};

struct UnkCostsMore_l51cc5c {
    bool operator()(const UnkSearchNode_b0068* a, const UnkSearchNode_b0068* b) const {
        return a->cost + a->estimate > b->cost + b->estimate;
    }
};

// The open list: a count with the node pointers behind it, unaligned.
typedef base::UnkCountedArray<UnkSearchNode_b0068*, 100> UnkSearchOpenList_l51cc5c;

inline void Resize(UnkSearchOpenList_l51cc5c& list, u32 count) {
    const u32 old = list.count;
    for (u32 i = old; i < count; ++i)
        new (&list.begin()[i]) UnkSearchNode_b0068*();
    list.count = count;
}

void fn_710051cc5c(UnkSearch_b0068* self) {
    UnkSearchOpenList_l51cc5c& open = *reinterpret_cast<UnkSearchOpenList_l51cc5c*>(self);
    std::pop_heap(open.begin(), open.end(), UnkCostsMore_l51cc5c());
    Resize(open, open.count - 1);
}
