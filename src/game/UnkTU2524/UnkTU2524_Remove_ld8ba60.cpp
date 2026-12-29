// Unit 2524: takes an object out of a table of lists, from the main list or else from the first slot list
// that holds it, and clears the object's flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkSlotted_ld8ba60 {
    u8 pad_0x0[0x3a4];
    bool field_0x3a4;
};

// Up to N elements in place, after their count.
template <class T, u32 N>
struct UnkFixedVector_ld8ba60 {
    u32 count;
    u8 storage[N * sizeof(T)];

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
};

struct UnkSlotTable_ld8ba60 {
    u8 pad_0x0[0x8];
    base::global::CRntVector<void*> all;                                 // 0x8
    UnkFixedVector_ld8ba60<base::global::CRntVector<void*>, 5> slots;  // 0x30
};
static_assert(__builtin_offsetof(UnkSlotTable_ld8ba60, slots) == 0x30, "UnkSlotTable_ld8ba60 layout");

// The first entry equal to `object`, or end() when it is not in the list.
static inline void** Find_ld8ba60(base::global::CRntVector<void*>& list, void* object) {
    for (u32 i = 0; i < list.count; ++i) {
        if (list.data[i] == object)
            return &list.data[i];
    }
    return list.end();
}

// Removes the entry at `index` by moving the last one into its place.
static inline void SwapErase_ld8ba60(base::global::CRntVector<void*>& list, u32 index) {
    if (index < list.count) {
        u32 last = list.count - 1;
        if (index < last)
            list.data[index] = list.data[last];
        list.count = last;
    }
}

void fn_7100d8ba60(UnkSlotTable_ld8ba60* table, UnkSlotted_ld8ba60* object) {
    void** found = Find_ld8ba60(table->all, object);
    if (found != table->all.end()) {
        SwapErase_ld8ba60(table->all, found - table->all.begin());
        object->field_0x3a4 = false;
        return;
    }
    base::global::CRntVector<void*>* slot = table->slots.begin();
    base::global::CRntVector<void*>* slots_end = table->slots.end();
    for (; slot != slots_end; ++slot) {
        found = Find_ld8ba60(*slot, object);
        if (found != slot->end())
            break;
    }
    if (slot != slots_end) {
        SwapErase_ld8ba60(*slot, found - slot->begin());
        object->field_0x3a4 = false;
    }
}
