// UnkTU2566 (the minimap's unit): hands the minimap's tuned colours to the render passes, and the current
// area's colours (by the area's kind and the map's state).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

// The minimap tunable's colours (g_tunable_minimap_manager).
struct UnkMinimapColors_le8fb5c {
    u8 pad_0x0[0x24];
    Vector3 field_0x24;
    Vector3 field_0x30;
    Vector3 field_0x3c;
    CVector3D field_0x48;
    CVector3D field_0x54;
    Vector3 field_0x60;
    Vector3 field_0x6c;
    Vector3 field_0x78;
    u8 pad_0x84[0x24];
    Vector3 field_0xa8;
    Vector3 field_0xb4;
    Vector3 field_0xc0;
};
static_assert(__builtin_offsetof(UnkMinimapColors_le8fb5c, field_0xc0) == 0xc0, "layout");

// A colour with its alpha.
struct UnkColor_le8fb5c {
    CVector3D rgb;
    f32 a;
};

struct UnkGameFlags_le8fb5c {
    u8 pad_0x0[0x2441];
    bool field_0x2441;
};

// The map's state flags.
struct UnkMinimapState_le8fb5c {
    bool field_0x0;
    bool field_0x1;
    bool field_0x2;
    u8 pad_0x3[0x8ad];
    f32 field_0x8b0;
};

// This function's own view of the map.
struct UnkMinimapSetter_le8fb5c {
    u8 pad_0x0[0x110];
    base::global::CStrId area;
    u8 pad_0x118[0xd63d68 - 0x118];
    UnkMinimapState_le8fb5c state;  // 0xd63d68
};
static_assert(__builtin_offsetof(UnkMinimapSetter_le8fb5c, state) == 0xd63d68, "layout");

static inline const UnkMinimapColors_le8fb5c& Colors() {
    return reinterpret_cast<const UnkMinimapColors_le8fb5c&>(g_tunable_minimap_manager);
}

static inline Vector3 Scaled(const Vector3& v, f32 factor) {
    return Vector3(v.x * factor, v.y * factor, v.z * factor);
}

void fn_7100e8fb5c(UnkMinimapSetter_le8fb5c* self, bool colors, bool area) {
    if (colors) {
        const UnkMinimapColors_le8fb5c& tunable = Colors();
        const UnkColor_le8fb5c first = {tunable.field_0x48, 1.0f};
        fn_7100219294(g_unk_7101d47300, 0x44213fb099a861a3, &first.rgb.x, 6);
        const UnkColor_le8fb5c second = {tunable.field_0x54, 1.0f};
        fn_7100219294(g_unk_7101d47300, 0x7f23f21cedda3536, &second.rgb.x, 6);
        const Vector3 color_3c = tunable.field_0x3c;
        const f32 third[3] = {color_3c.x, color_3c.y, color_3c.z};
        fn_7100219294(g_unk_7101d47300, 0xb94590d0d0d7a38e, third, 6);
        const Vector3 color_60 = tunable.field_0x60;
        const f32 fourth[3] = {color_60.x, color_60.y, color_60.z};
        fn_7100219294(g_unk_7101d47300, 0x2333d73f2bb4f379, fourth, 6);
        const Vector3 color_6c = tunable.field_0x6c;
        const f32 fifth[3] = {color_6c.x, color_6c.y, color_6c.z};
        fn_7100219294(g_unk_7101d47300, 0x48620bbd87ab24c0, fifth, 6);
        const Vector3 color_78 = tunable.field_0x78;
        const f32 sixth[3] = {color_78.x, color_78.y, color_78.z};
        fn_7100219294(g_unk_7101d47300, 0xe134bd7d84d91c3b, sixth, 6);
    }
    if (area) {
        const UnkMinimapColors_le8fb5c& tunable = Colors();
        const UnkMinimapState_le8fb5c& state = self->state;
        bool special;
        const Vector3* tuned;
        if (reinterpret_cast<const UnkGameFlags_le8fb5c*>(g_unk_7101d47310)->field_0x2441 &&
            (self->area.data == g_unk_71727c7fe8.data || self->area.data == g_unk_71727c7ff0.data ||
             self->area.data == g_unk_71727c8000.data)) {
            special = true;
            tuned = &tunable.field_0x30;
        } else {
            special = false;
            tuned = &tunable.field_0x24;
        }
        const Vector3 background = *tuned;
        fn_7100219294(g_unk_7101d47300, 0x8326972bd3d03767, &background.x, 6);
        const Vector3 color = state.field_0x2 ? tunable.field_0xb4 : tunable.field_0xa8;
        const Vector3 half = Scaled(color, 0.5f);
        fn_7100219294(g_unk_7101d47300, 0x64a1192276c42eb8, &half.x, 6);
        const Vector3 bright_color = special || state.field_0x1 ? tunable.field_0xc0 : Scaled(color, 3.0f);
        const f32 bright[3] = {bright_color.x, bright_color.y, bright_color.z};
        fn_7100219294(g_unk_7101d47300, 0x39e8a1b1791ff383, bright, 6);
        const f32 params[3] = {1.0f, state.field_0x0 ? 1.0f : 0.0f, state.field_0x8b0};
        fn_7100219294(g_unk_7101d47300, 0x02187b0175c717fb, params, 6);
    }
}
