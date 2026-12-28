// behaviortree::CFleeFromTargetAction's unit: asks for a flee point again. When it moved, the owner is sent there;
// when it is the one the action already has, the navigation is stopped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/behaviortree/CFleeFromTargetAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkFleeFromTarget_l3849ec;  // the action, as its update sees it

struct UnkFleeAction_l3847f4 {
    u8 pad_0x0[0x38];
    void* navigation;  // 0x38
    u8 pad_0x40[0x30];
    Vector3 point;  // 0x70
};

static inline bool IsNear(f32 a, f32 b) {
    const f32 low = a - 0.001f;
    const f32 high = a + 0.001f;
    return low <= b && high >= b;
}

// CLEANUP(steering): fixed-store: the parameter block built inline, its first members zeroed in one run
void fn_71003847f4(UnkFleeFromTarget_l3849ec* action) {
    auto* self = reinterpret_cast<UnkFleeAction_l3847f4*>(action);
    Vector3 point = self->point;
    bool out = false;
    bool in = true;
    if (!fn_7100383c80(action, reinterpret_cast<CVector3D*>(&point), &out, &in))
        return;

    if (IsNear(point.x, self->point.x) && IsNear(point.y, self->point.y) && IsNear(point.z, self->point.z)) {
        UnkParams params;
        __builtin_memset(params.field_0x8, 0, 13);
        __builtin_memset(params.field_0x20, 0, 16);
        params.field_0x30 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        params.field_0x18 = 0;
        params.field_0x1c = 1;
        fn_71006f4b0c(self->navigation, &params, 1);
    } else {
        self->point = point;
        fn_71003845a8(action);
    }
}
