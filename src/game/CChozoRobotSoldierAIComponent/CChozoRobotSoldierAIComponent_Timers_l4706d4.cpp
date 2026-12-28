// CChozoRobotSoldierAIComponent's unit: the per-frame step of the soldier's attack timers: the countdown at
// +0x14b18 that starts the attack, and the attack's own timer at +0x14b1c. While the manager's current actor
// is this one and the attack timer has started, +0x111c is raised to 0.1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkManager_71726af468.h"
#include "types.h"

struct UnkActorLife_l4706d4 {
    u8 pad_0x0[0x70];
    s32 state;
};

// The manager's view this function needs: its current actor.
struct UnkManagerView_l4706d4 {
    u8 pad_0x0[0x2a0];
    UnkActor* actor;

    bool IsCurrent(const UnkActor* other) const { return actor == other; }
};

struct UnkRobotSoldierAI_l4706d4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x7];
    bool field_0x3f;
    u8 pad_0x40[0x111c - 0x40];
    f32 field_0x111c;
    u8 pad_0x1120[0x121e - 0x1120];
    bool enabled;  // 0x121e
    u8 pad_0x121f[0x14b18 - 0x121f];
    f32 countdown;  // 0x14b18
    f32 timer;      // 0x14b1c, negative when stopped

    // As fn_7100472fa4.
    bool TimerRunning() const { return (timer >= 0.0f) & (timer < g_tunable_char_class_chozo_robot_soldier_ai_component.fTimeToChargeBeam); }
    bool TimerDone() const { return timer >= g_tunable_char_class_chozo_robot_soldier_ai_component.fTimeToChargeBeam; }
};
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l4706d4, timer) == 0x14b1c, "layout");

struct UnkRobotSoldierAI_b61a2;
void fn_7100471554(UnkRobotSoldierAI_b61a2* self, bool also);
void fn_710047363c(UnkRobotSoldierAI_b61a2* self);
struct UnkRobotSoldierAI_l473450;
bool fn_7100473450(UnkRobotSoldierAI_l473450* self);
void fn_71004737c0(UnkRobotSoldierAI_l4706d4* self);

static inline UnkManagerView_l4706d4* Manager_l4706d4() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return reinterpret_cast<UnkManagerView_l4706d4*>(g_unk_71726af468);
}

static inline f32 RandomUnit_l4706d4() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange_l4706d4(f32 low, f32 high) {
    return low + RandomUnit_l4706d4() * (high - low);
}

// Whether the owner's animation runs a CCharClassCrazyTrack.
static inline bool RunsCrazyTrack(UnkActor* owner) {
    auto* animation = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    return animation && fn_710117b348(animation, fn_7100cf3508());
}

static inline bool IsLifeState2(UnkActor* owner) {
    auto* life = static_cast<UnkActorLife_l4706d4*>(owner->field_0x1b8);
    return life && life->state == 2;
}

void fn_71004706d4(UnkRobotSoldierAI_l4706d4* self, f32 dt) {
    const bool blocked = !self->enabled || RunsCrazyTrack(self->owner) || IsLifeState2(self->owner);
    if (blocked) {
        if (self->timer >= 0.0f)
            fn_7100471554(reinterpret_cast<UnkRobotSoldierAI_b61a2*>(self), true);
    } else if (self->timer < 0.0f) {
        self->countdown -= dt;
        if (self->countdown <= 0.0f && fn_7100473450(reinterpret_cast<UnkRobotSoldierAI_l473450*>(self))) {
            self->countdown = RandomRange_l4706d4(
                g_tunable_char_class_chozo_robot_soldier_ai_component.fMinTimeToStartChargeBeam,
                g_tunable_char_class_chozo_robot_soldier_ai_component.fMaxTimeToStartChargeBeam);
            fn_710047363c(reinterpret_cast<UnkRobotSoldierAI_b61a2*>(self));
        }
    }

    if (self->timer >= 0.0f) {
        const f32 limit = g_tunable_char_class_chozo_robot_soldier_ai_component.fTimeToChargeBeam;
        const f32 previous = self->timer;
        self->timer = previous + dt;
        if (!(previous >= limit) && self->timer >= limit)
            fn_71004737c0(self);
    }

    if (Manager_l4706d4()->IsCurrent(self->owner)) {
        if ((self->TimerRunning() || self->TimerDone()) && self->field_0x3f && self->field_0x111c < 0.1f)
            self->field_0x111c = 0.1f;
    }
}
