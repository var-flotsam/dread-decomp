// CChozoRobotSoldierCannonShotAttack unit: asks the owner's aim action for the cannon's angle towards the
// target position, with the "init" animation (when playing) held at its last frame meanwhile; returns the
// angle in radians, or 0. Names and layouts are placeholders.
#include "game/CActionInstance.h"
#include "types.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1134.h"

using UnkAimAction = UnkTrackAction;

struct UnkPosition {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

struct UnkCannonShotAimState_l46534c {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    UnkPosition target;  // 0x50
};

struct UnkTrackObject_7101178010;
struct UnkPlayer_b42;

bool fn_7100b8fa7c(UnkAimAction* action, f32* angle, const base::math::Matrix44* matrix, u64* hash, UnkPosition* position,
                   bool flag, bool flag2);

f32 fn_710046534c(UnkCannonShot_l464fc4* shot) {
    auto* self = reinterpret_cast<UnkCannonShotAimState_l46534c*>(shot);
    f32 result = 0.0f;
    if (!self->owner->field_0x220)
        return result;

    UnkPosition position = {self->target.field_0x0, self->target.field_0x4, self->target.field_0x8};
    f32 angle;
    u64 hash;
    UnkTrack* track = CAnimationComponent_FindTrackByNameHash(self->owner->field_0x220, 0xf4061ff25a2163d6);
    UnkAimAction* action = fn_710070d500(track);
    if (action && fn_710009d50c(action->vf_0x18(), fn_7100b8f4e8())) {
        static base::global::CStrId s_init("init", true);
        auto* trackObject = reinterpret_cast<UnkTrackObject_7101178010*>(track);
        f32 time;
        if (CAnimationComponent_IsPlayingActionNameContaining(
                reinterpret_cast<UnkStruct_710117af10*>(self->owner->field_0x220),
                reinterpret_cast<UnkCls_710117af10**>(&s_init), false)) {
            time = fn_710070d89c(track);
            fn_710070d884(trackObject, false,
                          fn_7100c95f28(reinterpret_cast<UnkPlayer_b42*>(action)) - 1.0f);
        } else {
            time = -1.0f;
        }

        angle = 0.0f;
        hash = 0x5c8759f2b5b7c783;
        const base::math::Matrix44* matrix =
            &fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        bool accepted = fn_7100b8fa7c(action, &angle, matrix, &hash, &position, false, false);
        if (time >= 0.0f)
            fn_710070d884(trackObject, false, time);
        if (accepted)
            result = (f32)((f64)angle * 3.141592653589793 / 180.0);
    }
    return result;
}
