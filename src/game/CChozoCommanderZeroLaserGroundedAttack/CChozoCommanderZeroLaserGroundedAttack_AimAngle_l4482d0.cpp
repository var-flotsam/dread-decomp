// CChozoCommanderZeroLaserGroundedAttack: asks the owner's aim action for the "DC_Shot" angle towards the
// position held in the attack and returns it in radians, mirrored into [-pi/2, pi/2] in state 5, or 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIAimAction.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkPosition {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

struct UnkZeroLaserAim_l4482d0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x48];
    s32 state;  // 0x58
    u8 pad_0x5c[0x8];
    UnkPosition target;  // 0x64
};

// Mirrors an angle into [-pi/2, pi/2].
static inline f32 Mirror(f32 angle) {
    if (angle > 1.5707964f)
        return 3.1415927f - angle;
    if (angle < -1.5707964f)
        return -3.1415927f - angle;
    return angle;
}

// The aim action's angle towards the target, in radians; false (result untouched) when there is none.
static inline bool GetAimAngle(UnkZeroLaserAim_l4482d0* self, bool flag, f32& result) {
    if (!self->owner->field_0x220)
        return false;
    UnkAimAction* action =
        fn_710070d500(CAnimationComponent_FindTrackByNameHash(self->owner->field_0x220, 0xf4061ff25a2163d6));
    if (!action || !fn_710009d50c(action->vf_0x18(), fn_7100b8f4e8()))
        return false;
    f32 angle = 0.0f;
    const base::math::Matrix44* matrix =
        &fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    u64 hash = StringCrc64("DC_Shot", 7);
    if (!fn_7100b8fa7c(action, &angle, matrix, &hash, &self->target, flag, false))
        return false;
    result = (f32)((f64)angle * 3.141592653589793 / 180.0);
    return true;
}

f32 fn_71004482d0(UnkZeroLaserAim_l4482d0* self, bool flag) {
    f32 result = 0.0f;
    if (GetAimAngle(self, flag, result) && self->state == 5)
        result = Mirror(result);
    return result;
}
