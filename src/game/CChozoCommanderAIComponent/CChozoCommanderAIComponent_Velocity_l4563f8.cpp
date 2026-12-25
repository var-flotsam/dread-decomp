// CChozoCommanderAIComponent unit (tools/tu_map.py): fills the movement step's velocity. On a hyper-dash
// speed track it scales the aim direction (updated by the attack when it is a CChozoCommanderAttack) by
// the track's speed and the step time, capped once by the speed limit; otherwise, in the animation
// named by g_unk_71726c9508, it scales the current velocity.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CAttackComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkVec3fOps.h"
#include "reflected/CCharClassOverrideSpeedHyperDashTrack.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkSpeedTrack_l4563f8 {
    u8 pad_0x0[0x18];
    f32 speed;  // 0x18
};

struct UnkCommanderOwner_l4563f8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x30];
    void* attack;  // 0x258
};

struct UnkCommanderAttack_l4563f8 {
    void** vtable;

    // Slot 0xf8: turns the dash direction.
    void UpdateDirection(Vector3* direction) {
        reinterpret_cast<void (*)(UnkCommanderAttack_l4563f8*, Vector3*)>(vtable[0xf8 / 8])(this, direction);
    }
};

struct UnkCommanderAI_l4563f8 {
    u8 pad_0x0[0x30];
    UnkCommanderOwner_l4563f8* owner;  // 0x30
    u8 pad_0x38[0x1110];
    ReflectedObject* attack;  // 0x1148
    u8 pad_0x1150[0x14d84];
    Vector3 aim_dir;  // 0x15ed4
    f32 max_speed;      // 0x15ee0
    f32 scale;          // 0x15ee4
};
static_assert(__builtin_offsetof(UnkCommanderAI_l4563f8, aim_dir) == 0x15ed4, "layout");

struct UnkMoveStep_l4563f8 {
    f32 dt;
    u8 pad_0x4[0x5c];
    Vector3 velocity;  // 0x60
    Vector3 result;    // 0x6c
};

extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_71726c9508;

static inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

void fn_71004563f8(UnkCommanderAI_l4563f8* self, UnkMoveStep_l4563f8* step) {
    UnkAnimationComponent* animation = self->owner->animation;
    void* attack_component = self->owner->attack;
    if (!animation || !attack_component)
        return;

    UnkTrackQuery query;
    query.cls = CCharClassOverrideSpeedHyperDashTrack::refl_GetClass();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(animation, &query);
    if (query.result) {
        const f32 speed = reinterpret_cast<UnkSpeedTrack_l4563f8*>(query.result)->speed;
        if (fn_7101136308(attack_component)) {
            ReflectedObject* attack = self->attack;
            if (attack && fn_710009d50c(attack->refl_GetDynamicClass(), fn_7100426484()))
                reinterpret_cast<UnkCommanderAttack_l4563f8*>(attack)->UpdateDirection(&self->aim_dir);
        }
        step->velocity = self->aim_dir * speed * step->dt;
        if (Length(step->velocity) > self->max_speed) {
            step->velocity = self->max_speed * self->aim_dir;
            self->max_speed = __FLT_MAX__;
        }
        step->result = step->velocity;
    } else {
        UnkAnimationComponent* current = self->owner->animation;
        if (current && CAnimationComponent_IsPlayingActionNameContaining(
                           reinterpret_cast<UnkStruct_710117af10*>(current),
                           reinterpret_cast<UnkCls_710117af10**>(&g_unk_71726c9508), false))
            step->result = self->scale * step->velocity;
    }
}
