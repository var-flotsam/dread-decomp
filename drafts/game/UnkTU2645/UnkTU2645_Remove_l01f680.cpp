// Unit 2645: removes the entry whose weak handle points at an object from a list of weak handles
// with a parallel key array (swap with the last entry).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkWeakCtrl2 {
    void* obj;
    s64 generation;
};

struct UnkWeakHandle2 {
    UnkWeakCtrl2* ctrl;
    s64 generation;

    void* Get() const {
        if (ctrl != nullptr && ctrl->generation == generation && generation != -1)
            return ctrl->obj;
        return nullptr;
    }
};

struct UnkWeakList2 {
    u8 pad_0x0[0x10];
    UnkWeakHandle2* entries;
    u64* keys;
    u32 count;

    void RemoveKey(u64 key) {
        u32 n = count;
        if (n == 0)
            return;
        UnkWeakHandle2* e = entries;
        u64 i = 0;
        for (; i != n; ++i, ++e) {
            if (keys[i] == key)
                break;
        }
        if (i == n)
            return;
        u32 last = n - 1;
        if (last == (u32)i) {
            count = (u32)i;
            return;
        }
        *e = entries[last];
        keys[i] = keys[count - 1];
        count--;
    }
};

void fn_710101f680(UnkWeakList2* list, void* obj) {
    if (obj == nullptr)
        return;
    u32 n = list->count;
    if (n == 0)
        return;
    UnkWeakHandle2* it = list->entries;
    UnkWeakHandle2* next = it + 1;
    for (u32 left = n; left != 0; --left) {
        if (it->Get() == obj) {
            list->RemoveKey(list->keys[(u32)(it - list->entries)]);
            return;
        }
        it = next++;
    }
}
