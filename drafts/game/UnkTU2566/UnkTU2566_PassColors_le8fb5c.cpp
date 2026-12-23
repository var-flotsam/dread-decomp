// Unit 2566 (CMinimapManager::CTunableMinimapManager): hands the minimap's tuned colours to the render
// passes, and the current area's colours (by the area's kind and the map's state). Names and layouts
// are placeholders.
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
    CVector3D field_0x3c;
    CVector3D field_0x48;
    CVector3D field_0x54;
    CVector3D field_0x60;
    CVector3D field_0x6c;
    CVector3D field_0x78;
    u8 pad_0x84[0x24];
    Vector3 field_0xa8;
    Vector3 field_0xb4;
    Vector3 field_0xc0;
};
static_assert(__builtin_offsetof(UnkMinimapColors_le8fb5c, field_0xc0) == 0xc0, "UnkMinimapColors_le8fb5c layout");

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

struct UnkMinimapWorld_le8fb5c {
    u8 pad_0x0[0x110];
    base::global::CStrId field_0x110;
    u8 pad_0x118[0xd63c50];
    UnkMinimapState_le8fb5c state;
};
static_assert(__builtin_offsetof(UnkMinimapWorld_le8fb5c, state) == 0xd63d68, "UnkMinimapWorld_le8fb5c layout");

static inline const UnkMinimapColors_le8fb5c& Colors() {
    return reinterpret_cast<const UnkMinimapColors_le8fb5c&>(g_tunable_minimap_manager);
}

void fn_7100e8fb5c(UnkMinimapWorld_le8fb5c* self, bool colors, bool area) {
    if (colors) {
        const UnkMinimapColors_le8fb5c& tunable = Colors();
        UnkColor_le8fb5c first = {tunable.field_0x48, 1.0f};
        fn_7100219294(g_unk_7101d47300, 0x44213fb099a861a3, &first.rgb.x, 6);
        UnkColor_le8fb5c second = {tunable.field_0x54, 1.0f};
        fn_7100219294(g_unk_7101d47300, 0x7f23f21cedda3536, &second.rgb.x, 6);
        CVector3D third = tunable.field_0x3c;
        fn_7100219294(g_unk_7101d47300, 0xb94590d0d0d7a38e, &third.x, 6);
        CVector3D fourth = tunable.field_0x60;
        fn_7100219294(g_unk_7101d47300, 0x2333d73f2bb4f379, &fourth.x, 6);
        CVector3D fifth = tunable.field_0x6c;
        fn_7100219294(g_unk_7101d47300, 0x48620bbd87ab24c0, &fifth.x, 6);
        CVector3D sixth = tunable.field_0x78;
        fn_7100219294(g_unk_7101d47300, 0xe134bd7d84d91c3b, &sixth.x, 6);
    }
    if (area) {
        UnkMinimapState_le8fb5c& state = self->state;
        const UnkMinimapColors_le8fb5c& tunable = Colors();
        const bool special = reinterpret_cast<UnkGameFlags_le8fb5c*>(g_unk_7101d47310)->field_0x2441 &&
                             (self->field_0x110.data == g_unk_71727c7fe8.data ||
                              self->field_0x110.data == g_unk_71727c7ff0.data ||
                              self->field_0x110.data == g_unk_71727c8000.data);
        Vector3 background = special ? tunable.field_0x30 : tunable.field_0x24;
        fn_7100219294(g_unk_7101d47300, 0x8326972bd3d03767, &background.x, 6);
        const Vector3& color = state.field_0x2 ? tunable.field_0xb4 : tunable.field_0xa8;
        const f32 x = color.x;
        const f32 y = color.y;
        const f32 z = color.z;
        Vector3 half(x * 0.5f, y * 0.5f, z * 0.5f);
        fn_7100219294(g_unk_7101d47300, 0x64a1192276c42eb8, &half.x, 6);
        Vector3 bright;
        if (special || state.field_0x1)
            bright = tunable.field_0xc0;
        else
            bright = Vector3(x * 3.0f, y * 3.0f, z * 3.0f);
        fn_7100219294(g_unk_7101d47300, 0x39e8a1b1791ff383, &bright.x, 6);
        f32 params[3] = {1.0f, state.field_0x0 ? 1.0f : 0.0f, state.field_0x8b0};
        fn_7100219294(g_unk_7101d47300, 0x02187b0175c717fb, params, 6);
    }
}
