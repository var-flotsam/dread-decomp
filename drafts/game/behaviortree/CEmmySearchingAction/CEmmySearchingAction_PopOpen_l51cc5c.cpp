// behaviortree::CEmmySearchingAction's unit: pops the best node (lowest cost + estimate) off the
// search's open list, a heap at the start of the search. Names and layouts are placeholders.
#include <algorithm>
#include <string.h>

#include "types.h"

struct UnkSearch_b0068;

struct UnkSearchNode_l51cc5c {
    void** vtable;
    void* point;                     // 0x8
    UnkSearchNode_l51cc5c* parent;   // 0x10
    f32 cost;                        // 0x18
    f32 estimate;                    // 0x1c

    f32 Total() const { return cost + estimate; }
};

struct UnkSearchOpenList_l51cc5c {
    u32 count;
    u8 storage[100 * sizeof(UnkSearchNode_l51cc5c*)];

    UnkSearchNode_l51cc5c** begin() { return reinterpret_cast<UnkSearchNode_l51cc5c**>(storage); }
    UnkSearchNode_l51cc5c** end() { return begin() + count; }
    void Resize(u32 size) {
        if (size > count)
            memset(end(), 0, (size - count) * sizeof(UnkSearchNode_l51cc5c*));
        count = size;
    }
};

void fn_710051cc5c(UnkSearch_b0068* self) {
    UnkSearchOpenList_l51cc5c* open = reinterpret_cast<UnkSearchOpenList_l51cc5c*>(self);
    std::pop_heap(open->begin(), open->end(),
                  [](const UnkSearchNode_l51cc5c* const& a, const UnkSearchNode_l51cc5c* const& b) {
                      return a->Total() > b->Total();
                  });
    open->Resize(open->count - 1);
}
