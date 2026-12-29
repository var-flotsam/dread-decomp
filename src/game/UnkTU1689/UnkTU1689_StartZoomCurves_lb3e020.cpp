// GUI::CMapMenuController's unit (1689): works out the zoom-in time from the map's zoom bounds, hides the
// indicator and, by the menu's mode, starts the two curves that run the change.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCurveSettings.h"
#include "game/UnkCurve_7100eb7358.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

using base::global::CStrId;
using UnkString20 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

struct UnkMinimapOwner;

struct UnkMapIndicator_lb3e020 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* object;  // 0x10
};

struct UnkMapMenu_lb3e020 {
    u8 pad_0x0[0x268];
    UnkMapIndicator_lb3e020* indicator;  // 0x268
    u8 pad_0x270[0x4a8 - 0x270];
    CStrId focus_id;  // 0x4a8
    u32 focus_index;  // 0x4b0
    u8 pad_0x4b4[0x6f0 - 0x4b4];
    s32 mode;  // 0x6f0
    u8 pad_0x6f4[4];
    UnkCurve_7100eb7358 first;   // 0x6f8
    UnkCurve_7100eb7358 second;  // 0x7d0
    f32 field_0x8a8;
    f32 field_0x8ac;
};
static_assert(__builtin_offsetof(UnkMapMenu_lb3e020, second) == 0x7d0, "");
static_assert(__builtin_offsetof(UnkMapMenu_lb3e020, field_0x8a8) == 0x8a8, "");

struct UnkMapZoomData_lb3e020 {
    u8 pad_0x0[0xbc];
    f32 zoom;  // 0xbc
    u8 pad_0xc0[4];
    f32 zoom_limit;  // 0xc4
    f32 zoom_rate;   // 0xc8
    u8 pad_0xcc[0xd641d0 - 0xcc];
    CStrId focus_id;  // 0xd641d0
    u32 focus_index;  // 0xd641d8

    void SetFocus(const CStrId& id, u32 index) {
        focus_id = id;
        focus_index = index;
    }
};

void fn_7100b3e020(UnkMapMenu_lb3e020* self) {
    fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763d90[0]);
    UnkMapZoomData_lb3e020* map = static_cast<UnkMapZoomData_lb3e020*>(g_unk_7101d47310->field_0x2228);

    f32 limit = map->zoom_limit;
    f32 rate = map->zoom_rate;
    f32 zoom = map->zoom;
    f32 accel = rate * 9.0f;
    f32 widened = zoom * 1.2f;
    f32 target = limit > widened ? limit : widened;
    f32 time = sqrtf((target - zoom) / accel) + 0.1f;

    fn_71011cdc30(self->indicator ? self->indicator->object : nullptr, false);
    self->field_0x8a8 = self->field_0x8ac = -1.0f;

    switch (self->mode) {
    case 2: {
        self->field_0x8a8 = time * 0.6f;
        UnkCurve_7100eb7358* first = &self->first;
        {
            UnkCurveSettings settings{{zoom, target, time}, UnkString20("a2")};
            first->Set(settings);
            if (first->on)
                fn_7100eb7358(first, 0, 1);
        }
        fn_7100eb7358(first, 1, 0);
        UnkCurve_7100eb7358* second = &self->second;
        {
            UnkCurveSettings settings{{1.0f, 0.0f, time}, UnkString20("22")};
            second->Set(settings);
            if (second->on)
                fn_7100eb7358(second, 0, 1);
        }
        fn_7100eb7358(second, 1, 0);
        break;
    }
    case 1: {
        self->field_0x8a8 = 0.01f;
        if (self->focus_id.data != &g_string_pool->empty) {
            fn_7100e90e6c(reinterpret_cast<UnkMinimapOwner*>(map));
            map->SetFocus(self->focus_id, self->focus_index);
        }
        UnkCurve_7100eb7358* first = &self->first;
        {
            UnkCurveSettings settings{{target, zoom, time}, UnkString20("ia2i")};
            first->Set(settings);
            if (first->on)
                fn_7100eb7358(first, 0, 1);
        }
        fn_7100eb7358(first, 1, 0);
        UnkCurve_7100eb7358* second = &self->second;
        {
            UnkCurveSettings settings{{0.0f, 1.0f, time}, UnkString20("i22i")};
            second->Set(settings);
            if (second->on)
                fn_7100eb7358(second, 0, 1);
        }
        fn_7100eb7358(second, 1, 0);
        break;
    }
    }
}
