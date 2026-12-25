// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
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
#include "game/UnkGfx258_b0247.h"

static inline void BindItem(UnkGfx258_b0247* self, UnkRenderItem_b0247* item, bool flag) {
    fn_71001d010c(reinterpret_cast<UnkGfx_l1d010c*>(self), reinterpret_cast<UnkDrawItem_l1d010c*>(item), flag);
}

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
