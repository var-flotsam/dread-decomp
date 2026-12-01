#include "base/UnkMatrix44.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkTU174.h"
#include "game/UnkTU177.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkTU182.h"
#include "game/UnkTU194.h"
#include "game/UnkTU230.h"
#include "game/UnkTU258.h"
#include "game/UnkRntVector.h"
#include "game/UnkTU259.h"
#include "game/msapi/material/SAlpha.h"
#include "types.h"


struct UnkRenderItem_b0247 {
    u8 pad_0x0[0x18];
    u32 field_0x18;
    u8 pad_0x1c[0x2c];
    u32 field_0x48;
    u8 pad_0x4c[0x34];
    u8 field_0x80;
    u8 pad_0x81[0xcb];
    f32 field_0x14c[4];
    u8 pad_0x15c[0x10];
    f32 field_0x16c[4];
};

struct UnkRenderCmd_b0247 {
    void* field_0x0;
    UnkRenderItem_b0247* item;  // 0x8
};

struct UnkDrawState_b0247 {
    u8 pad_0x0[0x20];
    void* field_0x20[8];  // 0x20: indexed by field_0x98
    u8 pad_0x60[0x38];
    u32 field_0x98;
    u8 pad_0x9c[4];
    void* field_0xa0;
    void* field_0xa8;
    u32 field_0xb0;
    u32 field_0xb4;
    u32 field_0xb8;
    u8 pad_0xbc[4];
    void* field_0xc0;
    u8 pad_0xc8[8];
    u32 field_0xd0;
    u32 field_0xd4;
    u32 field_0xd8;
    u8 pad_0xdc[4];
    u32 field_0xe0[4];
    u8 pad_0xf0[0xc];
    u32 field_0xfc;
    u8 pad_0x100[0x30];
    u32 field_0x130;
    u8 pad_0x134[2];
    u8 field_0x136;
};

struct UnkDrawState2_b0247 {
    u8 pad_0x0[0xa0];
    void* field_0xa0[2];  // 0xa0: indexed by field_0xb0
    u32 field_0xb0;
    u8 pad_0xb4[4];
    void* field_0xb8;
    void* field_0xc0;
    u8 pad_0xc8[8];
    u32 field_0xd0;
    u32 field_0xd4;
    u32 field_0xd8;
    u8 pad_0xdc[4];
    f32 field_0xe0[4];
    u8 pad_0xf0[0x40];
    u32 field_0x130;
    u8 pad_0x134[2];
    u8 field_0x136;
};

struct UnkRenderEntry_b0247 {
    u8 pad_0x0[0x8];
    UnkRenderCmd_b0247* cmd;  // 0x8
    u8 pad_0x10[0x20];
    const UnkMatrix44* field_0x30;
};

struct UnkGfx258_b0247 {
    u8 pad_0x0[0x317a998];
    u32 field_0x317a998;
    u32 field_0x317a99c;
    u8 pad_0x317a9a0[0x317aa08 - 0x317a9a0];
    s32 field_0x317aa08[4];
    u8 pad_0x317aa18[0x317ab28 - 0x317aa18];
    const UnkMatrix44* field_0x317ab28;
    u8 pad_0x317ab30[0x317acc0 - 0x317ab30];
    UnkRenderItem_b0247* field_0x317acc0;
    u8 pad_0x317acc8[0x317add0 - 0x317acc8];
    u32 field_0x317add0;
    u8 pad_0x317add4[0x317ae18 - 0x317add4];
    u64 field_0x317ae18;
    u8 pad_0x317ae20[0x317af68 - 0x317ae20];
    void* field_0x317af68;
    void* field_0x317af70;
    u8 pad_0x317af78[0x3183650 - 0x317af78];
    s32 field_0x3183650;
    u8 pad_0x3183654[0x318366b - 0x3183654];
    u8 field_0x318366b;
};


static inline void BindItem(UnkGfx258_b0247* self, UnkRenderItem_b0247* item, bool flag) {
    fn_71001d010c(reinterpret_cast<UnkGfx_l1d010c*>(self), reinterpret_cast<UnkDrawItem_l1d010c*>(item), flag);
}










struct UnkSubmitGroup_b0247 {
    u8 pad_0x0[0x34];
    u32 count;  // 0x34
    u8* elements;  // 0x38
};

struct UnkSubmitList_b0247 {
    u8 pad_0x0[0x8];
    UnkRenderItem_b0247* item;  // 0x8
    u8 pad_0x10[0x8];
    u32 count;  // 0x18
};


struct UnkBoundItem_b0247 {
    void* ptr;
    u8 flag;  // 0x8
    u8 pad_0x9[7];
};

struct UnkBoundList_b0247 {
    UnkBoundItem_b0247* data;
    u32 size;  // 0x8
    u8 pad_0xc[0x1c];
    UnkRenderItem_b0247* item;  // 0x28
    u8 field_0x30;
    u8 field_0x31;
    u8 field_0x32;

    UnkBoundItem_b0247& operator[](u32 i) {
        if (size <= i)
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        return data[i];
    }
};

void fn_71001c5db4(UnkGfx258_b0247* self, UnkRenderEntry_b0247* entry) {
    UnkBoundList_b0247* list = reinterpret_cast<UnkBoundList_b0247*>(entry->cmd);
    UnkRenderItem_b0247* item = list->item;
    bool skip = list->field_0x31 ? !list->field_0x30 : true;
    if (!item)
        return;
    bool masked = (item->field_0x18 & self->field_0x317a998) == 0;
    if (skip != masked || skip)
        return;
    if (!list->field_0x32)
        fn_710015a260(0);
    self->field_0x317ab28 = entry->field_0x30;
    if (self->field_0x317acc0 == item) {
        g_unk_716e554938++;
    } else if (self->field_0x318366b) {
        BindItem(self, item, true);
    }
    u32 n = list->size;
    for (u32 i = 0; i < n; i++) {
        UnkBoundItem_b0247& element = (*list)[i];
        if (element.flag)
            fn_71001d03f8(self, element.ptr, true, true);
    }
    if (!list->field_0x32)
        fn_710015a260(1);
}
