// Unit 2645: removes the entry whose weak handle points at an object from a list of weak handles
// with a parallel key array (swap with the last entry).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkWeakCtrl {
    void* obj;
    s64 generation;
};

struct UnkWeakHandle {
    UnkWeakCtrl* ctrl;
    s64 generation;

    void* Get() const {
        if (ctrl != nullptr && ctrl->generation == generation && generation != -1)
            return ctrl->obj;
        return nullptr;
    }
};

struct UnkWeakList {
    u8 pad_0x0[0x8];
    UnkWeakHandle* entries;
    u64* keys;
    u32 count;

    void RemoveKey(u64 key) {
        u64 i = 0;
        for (; i != count; ++i) {
            if (keys[i] == key)
                break;
        }
        if (i == count)
            return;
        if ((u32)i == count - 1) {
            count = (u32)i;
            return;
        }
        entries[i] = entries[count - 1];
        keys[i] = keys[count - 1];
        count--;
    }
};

void fn_710101f770(UnkWeakList* list, void* obj) {
    if (obj == nullptr)
        return;
    u32 n = list->count;
    if (n == 0)
        return;
    UnkWeakHandle* begin = list->entries;
    UnkWeakHandle* it = begin;
    for (u64 left = n; left != 0; --left, ++it) {
        if (it->Get() == obj) {
            list->RemoveKey(list->keys[(u32)(it - begin)]);
            return;
        }
    }
}
