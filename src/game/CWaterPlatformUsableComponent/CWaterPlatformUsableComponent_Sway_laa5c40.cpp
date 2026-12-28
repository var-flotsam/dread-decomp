// CWaterPlatformUsableComponent unit (tools/tu_map.py): advances the platform's sway curve, sets the weight of
// its bone-control entry from it and rotates the entry by a slow sum of sines of the game time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkTimedCurve.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU399.h"
#include "game/UnkTU54.h"
#include "game/UnkWaterEntry_b57.h"
#include "game/UnkWaterOwner_b57.h"
#include "game/animtree/CAnimTreeControl.h"
#include "game/animtree/CBoneControl.h"
#include "types.h"

extern __attribute__((visibility("hidden"))) char g_unk_71727537f8[];

struct UnkLegNode;

struct UnkWaterPlatformSway_laa5c40 {
    u8 pad_0x0[0x30];
    UnkWaterOwner_b57* owner;
    u8 pad_0x38[0x564 - 0x38];
    f32 weight;  // 0x564
    UnkTimedCurve weight_curve;  // 0x568
};
static_assert(__builtin_offsetof(UnkWaterPlatformSway_laa5c40, weight_curve) == 0x568, "layout");

static inline UnkWaterEntry_b57* FindEntry_laa5c40(UnkWaterPlatformSway_laa5c40* self) {
    UnkWaterEntry_b57* e =
        reinterpret_cast<UnkWaterEntry_b57*>(fn_71002d57ac(self->owner->field_0x220->field_0x40, g_unk_71727537f8));
    return e && fn_710009d50c(e->vf_0x0(), fn_71002e2544()) ? e : nullptr;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100aa5c40(UnkWaterPlatformSway_laa5c40* self, f32 dt) {
    self->weight = fn_71000763c0(dt, &self->weight_curve);
    char* entry = reinterpret_cast<char*>(FindEntry_laa5c40(self));
    fn_71002d60c4(reinterpret_cast<UnkLegNode*>(entry), self->weight);

    f32 t = g_unk_7101d47310->field_0x2444 * 3.1415927f;
    f32 roll = sinf(t * 0.7f) * 0.5f + sinf(t * 1.6f) * 0.3f;
    f32 pitch = sinf(t);
    f32 yaw = sinf(t + t);
    base::math::Matrix44 rotation = fn_7100078fc8(base::math::Vector3(roll * 0.05f, pitch * 0.001f, yaw * 0.002f));
    fn_71002e28d0(entry, reinterpret_cast<char*>(&rotation));
}
