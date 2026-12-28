// Unit 811 (CEmmyAIComponent hint): drops the top of the heap of targets that starts the component, ordered
// by the sum of two floats of each target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <new>

#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkEmmyComp_b0275;

struct UnkHeapTarget_l560b98 {
    u8 pad_0x0[0x18];
    f32 field_0x18;  // 0x18
    f32 field_0x1c;  // 0x1c
};

struct UnkFartherTarget_l560b98 {
    bool operator()(const UnkHeapTarget_l560b98* a, const UnkHeapTarget_l560b98* b) const {
        return a->field_0x18 + a->field_0x1c > b->field_0x18 + b->field_0x1c;
    }
};

typedef base::UnkCountedArray<UnkHeapTarget_l560b98*, 0x64> UnkHeap_l560b98;

inline void Resize(UnkHeap_l560b98& heap, u32 count) {
    typedef UnkHeapTarget_l560b98* Item;
    const u32 old = heap.count;
    for (u32 i = old; i < count; ++i)
        new (&heap.begin()[i]) Item();
    heap.count = count;
}

void fn_7100560b98(UnkEmmyComp_b0275* self) {
    UnkHeap_l560b98& heap = *reinterpret_cast<UnkHeap_l560b98*>(self);
    std::pop_heap(heap.begin(), heap.end(), UnkFartherTarget_l560b98());
    Resize(heap, heap.count - 1);
}
