// Unit 1122 of tools/tu_map.py: the step of the unit 1124 family's kind-6 handler. When the owner's movement is
// in mode 1 and free, it is sent a parameter block with the direction to go; at the end of the path the owner
// follows, the handler's callback is called.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GetPathSegmentEntryOrFallback.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CEnemyMovement.h"
#include "game/GetPathSegmentEntryOrFallback.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1122.h"
#include "game/UnkTU1124.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "types.h"

using base::math::Vector3;


// The block sent to the movement (vtable g_unk_7101a24db8, kind 1).
struct UnkMoveParams_l702ec4 {
    void** vtable;
    UnkOpt_l702ec4<f32> speed;          // 0x8
    UnkOpt_l702ec4<u32> field_0x10;
    UnkOpt_l702ec4<Vector3> field_0x18;
    UnkOpt_l702ec4<Vector3> dir;        // 0x28
    u32 kind;                           // 0x38
    UnkOpt_l702ec4<bool> field_0x3c;
    UnkOpt_l702ec4<bool> field_0x3e;
    UnkOpt_l702ec4<bool> field_0x40;
    Vector3 field_0x44;
    bool has_0x44;
    bool field_0x51;
    bool has_0x51;

    UnkMoveParams_l702ec4() {
        speed.has = false;
        field_0x10.has = false;
        field_0x18.value.x = 0.0f;
        field_0x18.value.y = 0.0f;
        field_0x18.value.z = 0.0f;
        field_0x18.has = false;
        dir.value.x = 0.0f;
        dir.value.y = 0.0f;
        dir.value.z = 0.0f;
        dir.has = false;
        vtable = g_unk_7101a24db8 + 2;
        kind = 1;
        field_0x3c.has = false;
        field_0x3e.has = false;
        field_0x40.has = false;
        has_0x51 = false;
        field_0x44.x = 0.0f;
        field_0x44.y = 0.0f;
        field_0x44.z = 0.0f;
        has_0x44 = false;
    }
};
static_assert(__builtin_offsetof(UnkMoveParams_l702ec4, field_0x44) == 0x44, "layout");

// The original passes the time step on; the one-parameter declaration lacks it.
using UnkBaseStepFn = void (*)(UnkTU1123_b257c* self, f32 dt);

void fn_7100702ec4(UnkHandler_l702ec4* self, f32 dt) {
    UnkMovement_l702ec4* movement = self->owner->movement;
    if (!movement || fn_71010cc3a4(movement) != 1 || fn_71010cab0c(movement))
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    u32 mode = fn_71010cc3a4(movement);
    if (animation && mode == 4 && !fn_710117b348(animation, fn_7100c0f988()))
        return;

    Vector3 dir = movement->state.dir;
    dir.z = 0.0f;
    bool facing_back = movement->state.backwards;
    bool backwards = self->backwards.has ? self->backwards.value : false;
    f32 speed = self->speed.has ? self->speed.value : 0.0f;
    UnkMoveParams_l702ec4 params;
    params.speed.value = speed;
    params.speed.has = true;
    params.field_0x3c.value = true;
    params.field_0x3c.has = true;
    if (backwards == facing_back)
        params.dir.Set(dir);
    else
        params.dir.Set(Vector3(-dir.x, -dir.y, -dir.z));
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->owner->movement), &params, 1);

    UnkPathFollower_l702ec4* follower = self->owner->follower;
    if (follower && !fn_710035e53c(reinterpret_cast<char*>(&follower->path)) && fn_7100703058(self))
        self->callback.Call(self->owner);
    reinterpret_cast<UnkBaseStepFn>(fn_71007038c0)(reinterpret_cast<UnkTU1123_b257c*>(self), dt);
}
