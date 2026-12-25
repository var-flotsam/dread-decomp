// CEnemyMovement unit: turns a step's speed into the desired view direction and, during melee limit
// tracks, holds its x motion to what the enemy's melee pushes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

inline f32 Greater(f32 a, f32 b) {
    return a > b ? a : b;
}
inline f32 Smaller(f32 a, f32 b) {
    return a < b ? a : b;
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

// The callers' names for the movement and the step.
struct UnkMovement_l96b9e4;
struct UnkBody_l96b9e4;

void fn_71010cc6bc(UnkMovement_l96b9e4* movement, UnkBody_l96b9e4* body) {
    UnkEnemyMovement_cc6bc* self = reinterpret_cast<UnkEnemyMovement_cc6bc*>(movement);
    UnkMoveStep_cc6bc* step = reinterpret_cast<UnkMoveStep_cc6bc*>(body);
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
                // At or past the limit, on its side of zero.
                const f32 velocity = push + step->velocity.x;
                step->velocity.x = limit > 0.0f ? Greater(velocity, limit) : Smaller(velocity, limit);
                const f32 applied = push + step->applied.x;
                step->applied.x = limit > 0.0f ? Greater(applied, limit) : Smaller(applied, limit);
            }
        }
    }
    if (UnkMoveAI_cc6bc* ai = static_cast<UnkMoveAI_cc6bc*>(self->owner->field_0x240))
        ai->vf_0x5f0(step);
    UnkMoveAttackHolder_cc6bc* holder = reinterpret_cast<UnkMoveAttackHolder_cc6bc*>(self->owner->field_0x278);
    if (holder && holder->attack)
        holder->attack->vf_0xc0(step);
}
