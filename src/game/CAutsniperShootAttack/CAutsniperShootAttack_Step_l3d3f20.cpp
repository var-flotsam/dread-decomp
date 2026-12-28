// CAutsniperShootAttack's unit (tools/tu_map.py unit 576): the attack's step for its current state. Before the
// shot it gives up (state 7) once the target has been out of the area for too long, and it keeps aiming; then
// it runs the state's own step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkAreaOfInterest_b67a2 {
    void** vtable;

    bool vf_0x50(const CVector2D* point) {
        return reinterpret_cast<bool (*)(UnkAreaOfInterest_b67a2*, const CVector2D*)>(vtable[0x50 / 8])(this, point);
    }
};
UnkAreaOfInterest_b67a2* fn_7101102f3c(void* ai);

struct UnkAutsniperParams_l3d3f20 {
    u8 pad_0x0[0x11c];
    f32 max_outside_time;  // 0x11c
};

// The attack's fields this step reads and writes.
struct UnkAutsniperAttack_l3d3f20 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkAutsniperParams_l3d3f20* params;  // 0x28
    u8 pad_0x30[0x20];
    u32 state;  // 0x50
    u8 pad_0x54[0x34];
    f32 field_0x88;
    f32 lock_time;  // 0x8c
    u8 pad_0x90[0xc];
    f32 lock_timer;     // 0x9c
    f32 outside_timer;  // 0xa0
};
static_assert(__builtin_offsetof(UnkAutsniperAttack_l3d3f20, outside_timer) == 0xa0, "layout");

// The CAutsniperAIComponent flag the shot clears.
struct UnkAutsniperAI_l3d3f20 {
    u8 pad_0x0[0x27248];
    bool field_0x27248;
};

struct UnkAutsniperShootAttack_ovb0122;
struct UnkAutsniperAim_l3d5f44;
struct UnkSniperShootAttack_l3d6348;
struct UnkAutsniperShootAttack_l3d66f4;
struct UnkSelf_3d69b0;
struct UnkAutsniperSend_b58;
struct UnkAutsniperShootAttack_l3d6be0;
void fn_71003d57dc(UnkAutsniperShootAttack_ovb0122* self);
void fn_71003d5c7c(UnkAutsniperShootAttack_ovb0122* self, u32 state);
void fn_71003d5f44(UnkAutsniperAim_l3d5f44* self, f32 dt, bool track);
void fn_71003d6348(UnkSniperShootAttack_l3d6348* self, f32 dt);
void fn_71003d66f4(UnkAutsniperShootAttack_l3d66f4* self);
void CAutsniperShootAttack_UpdateBlockeableWarningTimers(UnkAutsniperShootAttack_ovb0122* self, f32 dt);
void CAutsniperShootAttack_TickBeforeShootTimerToState5(UnkSelf_3d69b0* self, f32 dt);
void CAutsniperShootAttack_AdvanceAfterShootTimer(UnkAutsniperSend_b58* self, f32 dt);
void fn_71003d6be0(UnkAutsniperShootAttack_l3d6be0* self, f32 dt);

// States 1 to 3 come before the shot.
static inline bool IsAiming(u32 state) {
    return state >= 1 && state <= 3;
}

static inline bool IsTargetInside(UnkAreaOfInterest_b67a2* area, UnkActor* owner) {
    UnkActor* target = fn_7100d7c990(owner);
    CVector2D point;
    f32 x = target->field_0x44;
    f32 y = target->field_0x54;
    f32 z = target->field_0x64;
    CVector3D position;
    position.x = x;
    position.y = y;
    position.z = z;
    fn_710007b430(&point, &position);
    return area->vf_0x50(&point);
}

void fn_71003d3f20(UnkAutsniperShootAttack_ovb0122* attack, f32 dt) {
    auto* self = reinterpret_cast<UnkAutsniperAttack_l3d3f20*>(attack);
    if (!IsAiming(self->state)) {
        if (self->state == 4) {
            self->lock_timer += dt;
            if (self->lock_timer >= self->lock_time)
                fn_71003d57dc(attack);
            if (self->field_0x88 < self->lock_time)
                fn_71003d5f44(reinterpret_cast<UnkAutsniperAim_l3d5f44*>(attack), dt, true);
        }
    } else {
        UnkAreaOfInterest_b67a2* area = fn_7101102f3c(self->owner->field_0x240);
        if (fn_7100df5740(g_unk_7101d47310) || (area && !IsTargetInside(area, self->owner)))
            self->outside_timer += dt;
        else
            self->outside_timer = 0.0f;
        if (self->outside_timer >= self->params->max_outside_time) {
            self->outside_timer = 0.0f;
            fn_71003d5c7c(attack, 7);
        } else {
            fn_71003d5f44(reinterpret_cast<UnkAutsniperAim_l3d5f44*>(attack), dt, true);
        }
    }
    switch (self->state) {
    case 1:
        fn_71003d6348(reinterpret_cast<UnkSniperShootAttack_l3d6348*>(attack), dt);
        break;
    case 2:
        fn_71003d66f4(reinterpret_cast<UnkAutsniperShootAttack_l3d66f4*>(attack));
        break;
    case 3:
        CAutsniperShootAttack_UpdateBlockeableWarningTimers(attack, dt);
        break;
    case 4:
        CAutsniperShootAttack_TickBeforeShootTimerToState5(reinterpret_cast<UnkSelf_3d69b0*>(attack), dt);
        break;
    case 5: {
        auto* animation = reinterpret_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        if (animation && fn_71011782ec(animation, 0x71b15e29dc542a11ull) && self->state != 6) {
            self->state = 6;
            auto* ai = reinterpret_cast<ReflectedObject*>(self->owner->field_0x240);
            auto* found = fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003da2e0())
                              ? reinterpret_cast<UnkAutsniperAI_l3d3f20*>(ai)
                              : nullptr;
            found->field_0x27248 = false;
        }
        break;
    }
    case 6:
        CAutsniperShootAttack_AdvanceAfterShootTimer(reinterpret_cast<UnkAutsniperSend_b58*>(attack), dt);
        break;
    case 7:
        fn_71003d6be0(reinterpret_cast<UnkAutsniperShootAttack_l3d6be0*>(attack), dt);
        break;
    }
}
