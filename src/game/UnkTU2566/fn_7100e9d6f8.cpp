// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/UnkNamedRegistry.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/UnkActor.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkMmOwner_b0199.h"
#include "game/UnkShape.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2565.h"
#include "game/UnkTU2566.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXformNode.h"
#include <new>

#include "types.h"
#include "game/CCharacterMovement.h"

using base::global::CStrId;
using base::reflection::CClass;

#define HIDDEN __attribute__((visibility("hidden")))

struct UnkMinimapOwner;
struct UnkMapData;
struct UnkBox_e9bf60;
struct UnkPlayer;
struct UnkFlagged;

struct UnkMmMap_b0199 {
    u8 unk_0x0[0x68];
    f32 origin[2];
};
struct UnkMmCamOwner2_b0199 {
    u8 unk_0x0[0x68];
    UnkMmMap_b0199* map;  // 0x68
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
void fn_7100e906bc(UnkMmOwner_b0199* self) {
    f32* p = self->cam;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    bool follow = false;
    if (player) {
        const CStrId* current = fn_7100de9bf8(g_unk_7101d47310);
        follow = self->field_0x110.data == current->data;
    }
    if (follow) {
        UnkShape* shape = fn_7100976588(static_cast<UnkFlagged*>(reinterpret_cast<UnkActor*>(player)->field_0x1f8));
        if (shape->field_0x60)
            shape->vf_0x98();
        const f32* b = &shape->field_0x40;
        f32 x0 = b[0], y0 = b[1], x1 = b[2], y1 = b[3];
        p[5] = 600.0f;
        p[3] = (x0 + x1) * 0.5f;
        p[4] = (y0 + y1) * 0.5f;
    }
    UnkMmMap_b0199* map = ((UnkMmCamOwner2_b0199*)self)->map;
    if (map) {
        const f32* pe = &g_unk_710164be30;
        f32 ox = map->origin[0];
        f32 cx = p[3], cy = p[4];
        f32 dx = cx - ox;
        f32 e = *pe;
        f32 e2 = e + e;
        p[0] = e2 * __builtin_floorf(dx / e2);
        p[0] = (e + map->origin[0]) + p[0];
        f32 dy = cy - map->origin[1];
        p[1] = e2 * __builtin_floorf(dy / e2);
        p[1] = (e + map->origin[1]) + p[1];
    }
    fn_7100e94254((UnkMinimapInput_b0200*)self);
}


struct UnkMmArg2_b0199 {
    u8 unk_0x0[0x20];
    bool field_0x20;
};

// The box around two points, `margin` to each side.
static inline UnkMinimapRect BoxAround_le9d6f8(const f32* a, const f32* b, f32 margin) {
    f32 min_x_a = a[0] - margin;
    f32 min_y_a = a[1] - margin;
    f32 min_x_b = b[0] - margin;
    f32 min_y_b = b[1] - margin;
    f32 max_x_a = a[0] + margin;
    f32 max_y_a = a[1] + margin;
    f32 max_x_b = b[0] + margin;
    f32 max_y_b = b[1] + margin;
    return UnkMinimapRect(min_x_a < min_x_b ? min_x_a : min_x_b, min_y_a < min_y_b ? min_y_a : min_y_b,
                          max_x_a > max_x_b ? max_x_a : max_x_b, max_y_a > max_y_b ? max_y_a : max_y_b);
}

bool fn_7100e9d6f8(UnkMmOwner_b0199* self, UnkMmArg2_b0199* arg) {
    if (fn_7100deac04(g_unk_7101d47310))
        return false;
    if (arg->field_0x20) {
        const f32* p = self->cam;
        fn_7100e906bc(self);
        f32 d0 = p[6] - p[0];
        f32 d1 = p[7] - p[1];
        f32 dist = d0 * d0 + d1 * d1;
        f32 d2 = p[8] - p[2];
        dist += d2 * d2;
        if (dist < 160000.0f) {
            const UnkMinimapRect box = BoxAround_le9d6f8(&p[6], &p[0], self->margin);
            fn_7100e796c4(((UnkMinimapManager_e9336c*)self)->field_0x118, (const UnkBox_e9bf60*)&box,
                          (const UnkBox_e9bf60*)&box);
        }
    }
    fn_7100e9d7fc((UnkMapData*)self);
    return false;
}
