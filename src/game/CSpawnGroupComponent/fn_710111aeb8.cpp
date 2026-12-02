#include "types.h"

struct UnkSpawnGroupList_ovb0065;

// A weak handle: use count at +0x8, target at +0x10.
struct Unk2_710111aeb8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    u32 field_0x8;     // 0x8
    void* field_0x10;  // 0x10
};

struct Unk0_710111aeb8 {
    Unk2_710111aeb8* field_0x0;  // 0x0
};

struct UnkSpawnGroupList_710111aeb8 {
    u8 pad_0x0[0x40];
    Unk0_710111aeb8* field_0x40;  // 0x40
    u32 field_0x48;                        // 0x48
};

static inline void ReleaseSlot(Unk0_710111aeb8& slot) {
    Unk2_710111aeb8* h = slot.field_0x0;
    if (h && --h->field_0x8 == 0)
        h->vf_0x10();
}

static inline void AssignSlot(Unk0_710111aeb8& dst, const Unk0_710111aeb8& src) {
    Unk2_710111aeb8* p = src.field_0x0;
    if (p) {
        ++p->field_0x8;
        Unk2_710111aeb8* old = dst.field_0x0;
        if (old && --old->field_0x8 == 0)
            old->vf_0x10();
        dst.field_0x0 = p;
    }
}

// Removes the handles whose target is gone from the list at +0x40.
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710111aeb8(UnkSpawnGroupList_ovb0065* self) {
    auto* list = reinterpret_cast<UnkSpawnGroupList_710111aeb8*>(self);
    u32 count = list->field_0x48;
    if (count == 0)
        return;
    Unk0_710111aeb8* data = list->field_0x40;
    Unk0_710111aeb8* it = data;
    while (it != data + count) {
        Unk2_710111aeb8* h = it->field_0x0;
        if (h && h->field_0x10) {
            ++it;
            continue;
        }
        u32 idx = static_cast<u32>(it - data);
        if (idx < count) {
            --count;
            if (idx < count) {
                ReleaseSlot(data[idx]);
                Unk0_710111aeb8* d = list->field_0x40;
                d[idx].field_0x0 = nullptr;
                AssignSlot(d[idx], d[count]);
            }
            if (list->field_0x48 > count) {
                for (u64 i = count; i < list->field_0x48; ++i)
                    ReleaseSlot(list->field_0x40[i]);
            }
            list->field_0x48 = count;
            data = list->field_0x40;
        }
        it = data + idx;
    }
}
