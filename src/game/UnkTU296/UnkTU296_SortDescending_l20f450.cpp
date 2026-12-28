// Unit 296: sorts a range of pointers (lo to hi, inclusive) in descending order of the key at +0xd0
// of the objects, storing each object's new position in +0xd8: a quicksort around the middle key,
// and a bubble sort for ranges of at most five.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSorted_ovb0262t {
    u8 pad_0x0[0xd0];
    s32 key;  // 0xd0
    u8 pad_0xd4[4];
    s32 index;  // 0xd8
};

// Puts the items at two positions in each other's place and tells them their new ones.
static inline void SwapItems(UnkSorted_ovb0262t** items, s32 i, s32 j) {
    UnkSorted_ovb0262t* a = items[i];
    items[i] = items[j];
    items[j] = a;
    items[i]->index = i;
    items[j]->index = j;
}

static inline void BubbleSort(s32 lo, s32 hi, UnkSorted_ovb0262t** items) {
    s32 n = hi - lo;
    for (s32 pass = 0; pass < n; ++pass) {
        for (s32 k = 0; k < n - pass; ++k) {
            UnkSorted_ovb0262t* a = items[lo + k];
            UnkSorted_ovb0262t* b = items[lo + k + 1];
            if (a->key < b->key) {
                items[lo + k] = b;
                items[lo + k + 1] = a;
                items[lo + k]->index = lo + k;
                items[lo + k + 1]->index = lo + k + 1;
            }
        }
    }
}

void fn_710020f450(s32 lo, s32 hi, UnkSorted_ovb0262t** items) {
    if (lo >= hi)
        return;
    if (hi - lo <= 4) {
        BubbleSort(lo, hi, items);
        return;
    }
    s32 pivot = items[(lo + hi) / 2]->key;
    s32 j = hi;
    s32 i = lo;
    do {
        while (items[i]->key > pivot)
            ++i;
        while (items[j]->key < pivot)
            --j;
        if (i <= j) {
            SwapItems(items, i, j);
            ++i;
            --j;
        }
    } while (i <= j);
    if (j > lo)
        fn_710020f450(lo, j, items);
    if (i < hi)
        fn_710020f450(i, hi, items);
}
