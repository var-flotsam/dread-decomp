// Unit 259: sorts the entries [lo, hi] of the pointer array at +0xc0140 by their key (+0x28), ascending:
// a quicksort that finishes ranges of up to five entries with a bubble sort.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSortEntry_l1d2984 {
    u8 pad_0x0[0x28];
    u32 key;  // 0x28
};

struct UnkSortOwner_l1d2984 {
    u8 pad_0x0[0xc0140];
    UnkSortEntry_l1d2984* entries[1];  // 0xc0140; the count is not known
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001d2984(UnkSortOwner_l1d2984* self, s32 lo, s32 hi) {
    if (lo >= hi)
        return;
    const s32 count = hi - lo;
    if (count <= 4) {
        for (s32 pass = 0; pass < count; pass++) {
            for (s32 k = 0; k < count - pass; k++) {
                UnkSortEntry_l1d2984* cur = self->entries[lo + k];
                UnkSortEntry_l1d2984* next = self->entries[lo + k + 1];
                if (cur->key > next->key) {
                    self->entries[lo + k] = next;
                    self->entries[lo + k + 1] = cur;
                }
            }
        }
        return;
    }
    UnkSortEntry_l1d2984* pivot = self->entries[(lo + hi) / 2];
    s32 i = lo;
    s32 j = hi;
    do {
        while (self->entries[i]->key < pivot->key)
            i++;
        while (self->entries[j]->key > pivot->key)
            j--;
        if (i <= j) {
            UnkSortEntry_l1d2984* tmp = self->entries[i];
            self->entries[i] = self->entries[j];
            self->entries[j] = tmp;
            i++;
            j--;
        }
    } while (i <= j);
    if (lo < j)
        fn_71001d2984(self, lo, j);
    if (i < hi)
        fn_71001d2984(self, i, hi);
}
