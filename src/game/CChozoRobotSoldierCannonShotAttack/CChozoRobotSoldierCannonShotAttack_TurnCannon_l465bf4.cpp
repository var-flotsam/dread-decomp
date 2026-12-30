// CChozoRobotSoldierCannonShotAttack unit: unless the owner's animation is in a recoil track or one of two
// states, turns the cannon angle toward its target at a full turn per second, wraps it to (-pi, pi] and
// writes it in degrees to the animation's property bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "types.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU54.h"

struct UnkCannonShot_l464fc4;

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726cba10;

struct UnkCannonTurn {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    f32 angle;         // 0x30
    f32 target_angle;  // 0x34
};

void fn_7100465bf4(UnkCannonTurn* self, f32 dt) {
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!animation || fn_710117b348(animation, fn_7100c471f8())) {
        return;
    }
    animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!animation || fn_710117ae38(animation, 0x984da61a47a2a7a1ULL, false)) {
        return;
    }
    if (fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xe50ff0ea4c40d857ULL, false)) {
        return;
    }

    self->target_angle = fn_710046534c(reinterpret_cast<UnkCannonShot_l464fc4*>(self));
    fn_710007a170(reinterpret_cast<UnkAim*>(&self->target_angle), self->angle);

    const f32 kTwoPi = 6.2831855f;
    f32 angle = self->angle;
    f32 target = self->target_angle;
    if (angle > target) {
        angle = angle + dt * -kTwoPi;
        self->angle = angle;
        if (angle < target) {
            angle = target;
            self->angle = target;
        }
    } else if (angle < target) {
        angle = dt * kTwoPi + angle;
        self->angle = angle;
        if (angle > target) {
            angle = target;
            self->angle = target;
        }
    }

    if (angle > 3.1415927f) {
        angle = angle + -kTwoPi;
        self->angle = angle;
    } else if (angle < -3.1415927f) {
        angle = angle + kTwoPi;
        self->angle = angle;
    }

    f32 degrees = (f32)((f64)(angle * 180.0f) / 3.14159265358979323846);
    fn_710033187c(
        reinterpret_cast<PropertyBag*>(static_cast<UnkAnimationComponent*>(self->owner->field_0x220)->field_0x80),
        g_unk_71726cba10, degrees);
}
