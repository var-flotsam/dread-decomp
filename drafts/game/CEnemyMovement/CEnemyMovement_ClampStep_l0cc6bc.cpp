// CEnemyMovement unit: turns a step's speed into the desired view direction and, during melee limit
// tracks, holds its x motion to what the enemy's melee pushes. Names and layouts are placeholders.
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassAllowMeleeLimitsTrack.h"
#include "reflected/CCharClassApplyMeleeMovementToEnemyTrack.h"
#include "reflected/CCharClassForceMoveInDesiredViewDirectionTrack.h"
#include "types.h"

// What one movement step carries.
struct UnkMoveStep_cc6bc {
    f32 dt;  // 0x0
    u8 pad_0x4[0x5c];
    base::math::CVector3D velocity;  // 0x60
    base::math::CVector3D applied;   // 0x6c
};

struct UnkMoveAI_cc6bc {
    void vf_0x5f0(UnkMoveStep_cc6bc* step) {
        reinterpret_cast<void (*)(UnkMoveAI_cc6bc*, UnkMoveStep_cc6bc*)>(
            (*reinterpret_cast<void***>(this))[0x5f0 / 8])(this, step);
    }
};
struct UnkMoveAttack_cc6bc {
    void vf_0xc0(UnkMoveStep_cc6bc* step) {
        reinterpret_cast<void (*)(UnkMoveAttack_cc6bc*, UnkMoveStep_cc6bc*)>(
            (*reinterpret_cast<void***>(this))[0xc0 / 8])(this, step);
    }
};
struct UnkMoveAttackHolder_cc6bc {
    u8 pad_0x0[0x1a0];
    UnkMoveAttack_cc6bc* attack;  // 0x1a0
};

// The enemy's melee: its push per second and its strength.
struct UnkMelee_cc6bc {
    u8 pad_0x0[0x10c];
    f32 push;  // 0x10c
    u8 pad_0x110[0x2ce8 - 0x110];
    f32 strength;  // 0x2ce8
};

// Adds the melee's push to a coordinate and keeps it at least, or at most, the limit.
inline void PushAtLeast(f32& value, const f32& push, const f32& limit) {
    const f32 pushed = push + value;
    value = pushed > limit ? pushed : limit;
}
inline void PushAtMost(f32& value, const f32& push, const f32& limit) {
    const f32 pushed = push + value;
    value = pushed < limit ? pushed : limit;
}

struct UnkEnemyMovement_cc6bc {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x38];
    base::math::CVector3D desired_dir;  // 0x70
    u8 pad_0x7c[0x1be1 - 0x7c];
    bool melee_limits;  // 0x1be1

    bool InTrack(const base::reflection::CClass* (*cls)()) {
        UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(owner->field_0x220);
        return animation && fn_710117b348(animation, cls());
    }
};

void fn_71010cc6bc(UnkEnemyMovement_cc6bc* self, UnkMoveStep_cc6bc* step) {
    using namespace base::math;
    if (self->InTrack(CCharClassForceMoveInDesiredViewDirectionTrack::refl_GetClass)) {
        f32 speed = Length(step->velocity);
        CVector3D dir = Normalized(self->desired_dir);
        CVector3D velocity = {speed * dir.x, speed * dir.y, speed * dir.z};
        step->velocity = velocity;
        step->applied = velocity;
    }
    if (self->melee_limits &&
        (self->InTrack(fn_7100cf3508) || self->InTrack(fn_7100d253f8) ||
         self->InTrack(CCharClassAllowMeleeLimitsTrack::refl_GetClass))) {
        UnkActor* enemy = fn_7100d7c990(self->owner);
        if (enemy && enemy->field_0x208 && enemy->field_0x220 &&
            fn_710117b348(static_cast<UnkAnimationComponent*>(enemy->field_0x220),
                          CCharClassApplyMeleeMovementToEnemyTrack::refl_GetClass())) {
            UnkMelee_cc6bc* melee = static_cast<UnkMelee_cc6bc*>(enemy->field_0x208);
            f32 limit = melee->strength * step->dt;
            f32 push = step->dt * melee->push;
            if (!IsNear(limit, 0.0f)) {
                if (limit > 0.0f) {
                    PushAtLeast(step->velocity.x, push, limit);
                    PushAtLeast(step->applied.x, push, limit);
                } else {
                    PushAtMost(step->velocity.x, push, limit);
                    PushAtMost(step->applied.x, push, limit);
                }
            }
        }
    }
    if (UnkMoveAI_cc6bc* ai = static_cast<UnkMoveAI_cc6bc*>(self->owner->field_0x240))
        ai->vf_0x5f0(step);
    UnkMoveAttackHolder_cc6bc* holder = reinterpret_cast<UnkMoveAttackHolder_cc6bc*>(self->owner->field_0x278);
    if (holder && holder->attack)
        holder->attack->vf_0xc0(step);
}
