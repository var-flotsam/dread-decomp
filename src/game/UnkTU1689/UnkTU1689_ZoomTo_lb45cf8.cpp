// GUI::CMapMenuController's unit (1689): starts a zoom curve from the map's current zoom to `target`,
// taking a time from the distance and `speed` (or `min_time`), and records the longer of the two.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkMapData.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

using UnkString20 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

// The values a curve runs between and how long it takes.
struct UnkCurveRange_lb45cf8 {
    f32 off_value;
    f32 on_value;
    f32 duration;
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings_lb45cf8 {
    UnkCurveRange_lb45cf8 range;
    UnkString20 modifiers;
    u32 mode;

    UnkCurveSettings_lb45cf8(const UnkCurveRange_lb45cf8& r, const char* shape)
        : range(r), modifiers(shape), mode(0) {}
};

// A curve that runs between an off and an on value (as fn_7100eb7358 drives it).
struct UnkModifier_lb45cf8 {
    UnkTimedCurve curve;
    UnkCurveRange_lb45cf8 range;  // 0x50
    UnkString20 modifiers;        // 0x60
    u32 mode;                     // 0xc8
    u8 pad_0xcc[4];
    f32 value;                    // 0xd0
    bool forward;                 // 0xd4
    bool on;                      // 0xd5

    // Takes `settings`; returns whether the on value or the shaping changed.
    bool Set(const UnkCurveSettings_lb45cf8& settings) {
        bool same = settings.range.on_value == range.on_value &&
                    CRntString_KeysDiffer(settings.modifiers.Str(), modifiers.Str());
        range = settings.range;
        CRntString_Assign(modifiers.Str(), settings.modifiers.Str());
        mode = settings.mode;
        return !same;
    }
};
static_assert(__builtin_offsetof(UnkModifier_lb45cf8, on) == 0xd5, "");

struct UnkMapMenu_lb45cf8 {
    u8 pad_0x0[0xc];
    f32 zoom_time;                // 0xc
    UnkModifier_lb45cf8 zoom;     // 0x10
};

// As its caller declares it (src/game/UnkTU1689/UnkTU1689_MapMenu_ovb0203.cpp).
struct UnkMapMenuController_ovb0203;

void fn_7100b45cf8(UnkMapMenuController_ovb0203* menu, f32 target, f32 speed, f32 min_time) {
    UnkMapMenu_lb45cf8* self = reinterpret_cast<UnkMapMenu_lb45cf8*>(menu);
    f32 current = fn_7100e8d8b0()->zoom;
    f32 time = min_time;
    if (speed > 0.0f)
        time = sqrtf(fabsf(target - current) / speed) + 0.1f;
    UnkModifier_lb45cf8* zoom = &self->zoom;
    {
        UnkCurveRange_lb45cf8 range = {current, target, time};
        UnkCurveSettings_lb45cf8 settings(range, "s");
        zoom->Set(settings);
        if (zoom->on)
            fn_7100eb7358(zoom, 0, 1);
    }
    fn_7100eb7358(zoom, 1, 0);
    self->zoom_time = time > min_time ? time : min_time;
}
