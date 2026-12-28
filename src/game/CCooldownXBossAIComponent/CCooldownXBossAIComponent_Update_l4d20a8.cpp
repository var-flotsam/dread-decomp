// CCooldownXBossAIComponent's unit (754): the update. In state 1 it moves the attack's value by the current
// phase's rate or moves the target position, then runs the timer and checks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CAttackComponent.h"
#include "game/CCooldownXBossAIComponent.h"
#include "game/CGrabComponent.h"
#include "game/UnkCooldownXTunable.h"
#include "types.h"

using base::math::CVector3D;

struct UnkBossAI_l3ae15c;
struct UnkCooldownXBoundsAI_ovb0088;
struct UnkMover;
struct UnkCooldownXAI_l4d4a98;

struct UnkCooldownXValueObject_l4d20a8 {
    struct VTable {
        u8 pad_0x0[0x168];
        void (*set_value)(UnkCooldownXValueObject_l4d20a8* self, f32 value, bool flag);  // 0x168
    };

    VTable* vtable;
    u8 pad_0x8[0x4c];
    f32 value;  // 0x54
};

struct UnkCooldownXOwner_l4d20a8 {
    u8 pad_0x0[0x1b8];
    UnkCooldownXValueObject_l4d20a8* value_object;  // 0x1b8
    u8 pad_0x1c0[0x98];
    void* attack;  // 0x258
    void* grab;    // 0x260
};

struct UnkCooldownXPhaseState_l4d20a8 {
    s32 phase;  // 0x0
    f32 timer;  // 0x4
};

struct UnkCooldownXAI_l4d20a8 {
    struct VTable {
        u8 pad_0x0[0x208];
        void (*set_state)(UnkCooldownXAI_l4d20a8* self, s32 state, bool flag);  // 0x208
    };

    VTable* vtable;
    u8 pad_0x8[0x28];
    UnkCooldownXOwner_l4d20a8* owner;  // 0x30
    u8 pad_0x38[0x1108];
    s32 state;  // 0x1140
    u8 pad_0x1144[0x1453c];
    UnkCooldownXPhaseState_l4d20a8 phase_state;  // 0x15680
    u8 pad_0x15688[0x198];
    CVector3D position;  // 0x15820
    u8 pad_0x1582c[0xa];
    bool leave_grab;  // 0x15836
};
static_assert(__builtin_offsetof(UnkCooldownXAI_l4d20a8, phase_state) == 0x15680, "layout");
static_assert(__builtin_offsetof(UnkCooldownXAI_l4d20a8, position) == 0x15820, "layout");
static_assert(__builtin_offsetof(UnkCooldownXAI_l4d20a8, leave_grab) == 0x15836, "layout");

void fn_71003ae15c(UnkBossAI_l3ae15c* self, f32 dt);
struct UnkCooldownXBoss_l4d262c;  // the same component, as the step that aims it lays it out
void fn_71004d262c(UnkCooldownXBoss_l4d262c* self, f32 dt, CVector3D* position);
struct UnkCooldownAI_l4d29dc;
void fn_71004d29dc(UnkCooldownAI_l4d29dc* self);
void fn_71004d2cc4(UnkCooldownXBoundsAI_ovb0088* self);

inline void PhaseRange(const UnkCooldownXTunable_l4d20a8& tunable, s32 phase, f32& high, f32& low) {
    switch (phase) {
    case 0:
        high = tunable.phases[0].high; low = tunable.phases[0].low; break;
    case 1:
        high = tunable.phases[1].high; low = tunable.phases[1].low; break;
    case 2:
        high = tunable.phases[2].high; low = tunable.phases[2].low; break;
    case 3:
        high = tunable.phases[3].high; low = tunable.phases[3].low; break;
    default:
        high = 0.0f; low = 0.0f; break;
    }
}

void fn_71004d20a8(UnkCooldownXAI_l4d20a8* self, f32 dt) {
    UnkCooldownXPhaseState_l4d20a8& phase_state = self->phase_state;
    fn_71003ae15c(reinterpret_cast<UnkBossAI_l3ae15c*>(self), dt);
    if (self->leave_grab && !fn_710113d83c(self->owner->grab) && self->state != 1)
        self->vtable->set_state(self, 1, true);
    if (self->state == 1) {
        if (fn_7101136308(self->owner->attack)) {
            fn_71004d2258(reinterpret_cast<UnkCooldownXBoss_l4d2258*>(self), dt);
            if (UnkCooldownXValueObject_l4d20a8* object = self->owner->value_object) {
                const f32 current = object->value;
                const UnkCooldownXTunable_l4d20a8& tunable = g_tunable_char_class_cooldown_x_boss_ai_component;
                f32 high, low;
                PhaseRange(tunable, phase_state.phase, high, low);
                // The value moves across the phase's range in the tunable's duration.
                const f32 value = current + (high - low) / tunable.duration * dt;
                const f32 max = tunable.phases[0].high;
                object->vtable->set_value(object, value < max ? value : max, true);
            }
        } else {
            fn_71004d24d0(reinterpret_cast<UnkMover*>(self), &self->position, dt);
            fn_71004d262c(reinterpret_cast<UnkCooldownXBoss_l4d262c*>(self), dt, &self->position);
        }
    }
    if (phase_state.timer > 0.0f) {
        phase_state.timer -= dt;
        if (phase_state.timer < 0.0f)
            phase_state.timer = 0.0f;
    }
    fn_71004d28cc(reinterpret_cast<UnkCooldownXAI_l4d4a98*>(self));
    fn_71004d29dc(reinterpret_cast<UnkCooldownAI_l4d29dc*>(self));
    fn_71004d2cc4(reinterpret_cast<UnkCooldownXBoundsAI_ovb0088*>(self));
}
