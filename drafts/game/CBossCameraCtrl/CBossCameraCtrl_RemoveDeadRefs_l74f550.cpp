// Unit CBossCameraCtrl: removes the handles whose target is gone from a handle list, shifting the rest down.
// Names and layouts are placeholders.
#include "types.h"

struct UnkBossCameraCtrl_l74f550;

// A weak handle: use count at +0x8, target at +0x10.
struct UnkHandle_l74f550 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    u32 field_0x8;     // 0x8
    void* field_0x10;  // 0x10
};

struct UnkSlot_l74f550 {
    UnkHandle_l74f550* field_0x0;  // 0x0
};

struct UnkBossCameraCtrlList_l74f550 {
    u8 pad_0x0[0x2a0];
    UnkSlot_l74f550* field_0x2a0;  // 0x2a0
    u32 field_0x2a8;               // 0x2a8
};

static inline void ReleaseSlot(UnkSlot_l74f550& slot) {
    UnkHandle_l74f550* h = slot.field_0x0;
    if (h && --h->field_0x8 == 0)
        h->vf_0x10();
}

static inline void AssignSlot(UnkSlot_l74f550& dst, const UnkSlot_l74f550& src) {
    UnkHandle_l74f550* p = src.field_0x0;
    if (p) {
        ++p->field_0x8;
        ReleaseSlot(dst);
        dst.field_0x0 = p;
    }
}

void fn_710074f550(UnkBossCameraCtrl_l74f550* self) {
    auto* list = reinterpret_cast<UnkBossCameraCtrlList_l74f550*>(self);
    u32 count = list->field_0x2a8;
    if (count == 0)
        return;
    UnkSlot_l74f550* data = list->field_0x2a0;
    UnkSlot_l74f550* it = data;
    while (data + count != it) {
        UnkHandle_l74f550* h = it->field_0x0;
        if (h && h->field_0x10) {
            ++it;
            continue;
        }
        u32 pos = it - data;
        u32 idx = static_cast<u32>(pos);
        if (count > pos) {
            ReleaseSlot(data[idx]);
            if (list->field_0x2a8 - 1 > pos) {
                u64 i = idx;
                do {
                    UnkSlot_l74f550* d = list->field_0x2a0;
                    d[i].field_0x0 = nullptr;
                    AssignSlot(d[i], d[i + 1]);
                    ReleaseSlot(list->field_0x2a0[i + 1]);
                    ++i;
                } while (i < list->field_0x2a8 - 1);
            }
            count = list->field_0x2a8 - 1;
        }
        data = list->field_0x2a0;
        list->field_0x2a8 = count;
        it = data + idx;
    }
}
