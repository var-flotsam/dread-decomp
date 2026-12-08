// nn::atk-ish unit 2772: looks an id up in a bank's data and loads the item it names (as a wave index or a
// whole file). Names and layouts are placeholders.
#include "game/UnkAtkInfo_b0150.h"
#include "game/UnkAtkLoader.h"
#include "game/UnkTU2772.h"
#include "types.h"

struct UnkAtkBankView_b0148 {
    u8 storage[0x10];
};
void fn_71012304b4(UnkAtkBankView_b0148* view, void* data);

struct UnkAtkLookup_b0148 {
    u32 index;  // 0x0
    u32 field_0x4;
    u32 field_0x8;
    u8 field_0xc;
    u8 pad_0xd[0xb];
};
bool fn_7101230604(UnkAtkBankView_b0148* view, UnkAtkLookup_b0148* out, u32 id, u32 flags);

struct UnkAtkHeap_b0150;
bool fn_7101211e48(UnkAtkLoader* self, u32 id, u32 index, UnkAtkHeap_b0150* heap, void* arg);

bool fn_7101212af8(UnkAtkLoader* self, void* data, u32 id, void* heap) {
    if (data) {
        u32 item;
        u32 index;
        {
            UnkAtkBankView_b0148 view;
            fn_71012304b4(&view, data);
            UnkAtkLookup_b0148 lookup;
            lookup.field_0xc = 0;
            lookup.field_0x8 = 0;
            bool found = fn_7101230604(&view, &lookup, id, 0);
            item = found ? lookup.index : 0xffffffff;
            if (!found)
                return false;
            index = lookup.field_0x4;
        }
        UnkAtkInfo_b0150 info;
        info.field_0x0 = -1;
        info.flag = 0;
        if (fn_7101206ed4(self->archive, item, &info)) {
            if (info.flag) {
                if (fn_7101211e48(self, item, index, (UnkAtkHeap_b0150*)heap, nullptr))
                    return true;
            } else {
                if (fn_7101211d30(self, fn_71012069f8(self->archive, item), heap, nullptr, 1))
                    return true;
            }
        }
    }
    return false;
}
