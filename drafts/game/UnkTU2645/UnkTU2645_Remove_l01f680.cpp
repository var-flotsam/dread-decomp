// Unit 2645: removes the entry whose weak handle points at an object from a list of weak handles
// with a parallel key array (swap with the last entry). Names and layouts are placeholders.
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
        u32 i = 0;
        for (; i < count; ++i) {
            if (keys[i] == key)
                break;
        }
        if (i == count)
            return;
        if (i == count - 1) {
            count = i;
            return;
        }
        entries[i] = entries[count - 1];
        keys[i] = keys[count - 1];
        count--;
    }

    void Remove(void* obj) {
        UnkWeakHandle2* end = entries + count;
        UnkWeakHandle2* it = entries;
        for (; it != end; ++it) {
            if (it->Get() == obj)
                break;
        }
        if (it == end)
            return;
        RemoveKey(keys[(u32)(it - entries)]);
    }
};

void fn_710101f680(UnkWeakList2* list, void* obj) {
    if (obj == nullptr)
        return;
    list->Remove(obj);
}
