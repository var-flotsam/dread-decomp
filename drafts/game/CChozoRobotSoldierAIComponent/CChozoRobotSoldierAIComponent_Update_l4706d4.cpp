// CChozoRobotSoldierAIComponent's unit (tools/tu_map.py unit 694): the per-frame step of the component's
// timers (+0x14b18 countdown, +0x14b1c running timer) and its raise of +0x111c while the AI manager's
// focus is this owner. Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkManager_71726af468.h"
#include "types.h"

extern "C" int rand();

// The tuning's countdown range (+0x24 to +0x28) and the running timer's limit (+0x2c).
struct UnkRobotSoldierTuning_l4706d4 {
    u8 pad_0x0[0x24];
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
};

// The owner's life object: its state at +0x70.
struct UnkRobotSoldierLife_l4706d4 {
    u8 pad_0x0[0x70];
    s32 state;
};

// The manager's focus actor at +0x2a0.
struct UnkManagerFocus_l4706d4 {
    u8 pad_0x0[0x2a0];
    UnkActor* focus;
};

struct UnkRobotSoldierAI_b61a2;

// The two timers at +0x14b18.
struct UnkRobotSoldierTimers_l4706d4 {
    f32 countdown;
    f32 running;  // negative when stopped
};

struct UnkRobotSoldierAI_l4706d4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x7];
    bool field_0x3f;
    u8 pad_0x40[0x111c - 0x40];
    f32 field_0x111c;
    u8 pad_0x1120[0x121e - 0x1120];
    bool field_0x121e;
    u8 pad_0x121f[0x14b18 - 0x121f];
    UnkRobotSoldierTimers_l4706d4 timers;
};

void fn_7100471554(UnkRobotSoldierAI_b61a2* self, bool also);
void fn_710047363c(UnkRobotSoldierAI_b61a2* self);
bool fn_7100473450(UnkRobotSoldierAI_b61a2* self);
void fn_71004737c0(UnkRobotSoldierAI_b61a2* self);

static inline const UnkRobotSoldierTuning_l4706d4& Tuning() {
    return reinterpret_cast<const UnkRobotSoldierTuning_l4706d4&>(g_tunable_char_class_chozo_robot_soldier_ai_component);
}

static inline UnkManager_71726af468* GetManager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return g_unk_71726af468;
}

// Whether the owner's animation plays a crazy track.
static inline bool IsTracking(UnkActor* owner) {
    auto* animation = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    return animation && fn_710117b348(animation, fn_7100cf3508());
}

// Whether the owner's life object is in state 2.
static inline bool IsLifeState2(UnkActor* owner) {
    auto* life = static_cast<UnkRobotSoldierLife_l4706d4*>(owner->field_0x1b8);
    return life && life->state == 2;
}

void fn_71004706d4(UnkRobotSoldierAI_l4706d4* self, f32 dt) {
    UnkRobotSoldierAI_b61a2* base = reinterpret_cast<UnkRobotSoldierAI_b61a2*>(self);
    UnkRobotSoldierTimers_l4706d4& timers = self->timers;
    if (!self->field_0x121e || IsTracking(self->owner)) {
        if (timers.running >= 0.0f)
            fn_7100471554(base, true);
    } else if (IsLifeState2(self->owner)) {
        if (timers.running >= 0.0f)
            fn_7100471554(base, true);
    } else if (timers.running < 0.0f) {
        timers.countdown -= dt;
        if (timers.countdown <= 0.0f && fn_7100473450(base)) {
            const f32 low = Tuning().field_0x24;
            const f32 high = Tuning().field_0x28;
            timers.countdown = low + (high - low) * static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
            fn_710047363c(base);
        }
    }

    if (timers.running >= 0.0f) {
        const f32 limit = Tuning().field_0x2c;
        const f32 previous = timers.running;
        timers.running = previous + dt;
        if (!(previous >= limit) && timers.running >= limit)
            fn_71004737c0(base);
    }

    if (reinterpret_cast<UnkManagerFocus_l4706d4*>(GetManager())->focus == self->owner) {
        const f32 limit = Tuning().field_0x2c;
        const f32 running = timers.running;
        if ((running >= limit || ((running >= 0.0f) & (running < limit))) && self->field_0x3f &&
            self->field_0x111c < 0.1f)
            self->field_0x111c = 0.1f;
    }
}
