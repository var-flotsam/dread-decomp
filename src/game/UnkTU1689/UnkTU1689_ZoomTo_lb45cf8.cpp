// GUI::CMapMenuController's unit (1689): starts a zoom curve from the map's current zoom to `target`,
// taking a time from the distance and `speed` (or `min_time`), and records the longer of the two.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../game_aca57c/UnkBufferString.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCurveSettings.h"
#include "game/UnkCurve_7100eb7358.h"
#include "game/UnkMapData.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

using UnkString20 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

struct UnkMapMenu_lb45cf8 {
    u8 pad_0x0[0xc];
    f32 zoom_time;                // 0xc
    UnkCurve_7100eb7358 zoom;     // 0x10
};

// As its caller declares it (src/game/UnkTU1689/UnkTU1689_MapMenu_ovb0203.cpp).
struct UnkMapMenuController_ovb0203;

void fn_7100b45cf8(UnkMapMenuController_ovb0203* menu, f32 target, f32 speed, f32 min_time) {
    UnkMapMenu_lb45cf8* self = reinterpret_cast<UnkMapMenu_lb45cf8*>(menu);
    f32 current = fn_7100e8d8b0()->zoom;
    f32 time = min_time;
    if (speed > 0.0f)
        time = sqrtf(fabsf(target - current) / speed) + 0.1f;
    UnkCurve_7100eb7358* zoom = &self->zoom;
    {
        UnkCurveRange range = {current, target, time};
        UnkCurveSettings settings{range, UnkString20("s")};
        zoom->Set(settings);
        if (zoom->on)
            fn_7100eb7358(zoom, 0, 1);
    }
    fn_7100eb7358(zoom, 1, 0);
    self->zoom_time = time > min_time ? time : min_time;
}
