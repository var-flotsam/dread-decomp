// CChozoRobotSoldierAIComponent's unit: picks the role (0 or 1, or the forced one at +0x14b84) of this robot
// soldier from the manager's current actor, the attack timers, the other soldiers and the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2702.h"
#include "types.h"

// The manager's view this function needs: its current actor.
struct UnkManagerView_l470cac {
    u8 pad_0x0[0x2a0];
    UnkActor* actor;

    bool IsCurrent(const UnkActor* other) const { return actor == other; }
};

struct UnkSoldierEntry_l470cac {
    u8 pad_0x0[0x10];
    UnkRobotSoldierAI_A2_b69* ai;
};

struct UnkSoldierList_l470cac {
    UnkSoldierEntry_l470cac** data;
    u32 count;

    UnkSoldierEntry_l470cac** begin() { return data; }
    UnkSoldierEntry_l470cac** end() { return data + count; }
};

struct UnkRobotSoldierAI_l470cac {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x7];
    bool field_0x3f;
    u8 pad_0x40[0x19c0 - 0x40];
    bool field_0x19c0;
    u8 pad_0x19c1[0x14b1c - 0x19c1];
    f32 timer;  // 0x14b1c, negative when stopped
    u8 pad_0x14b20[0x14b80 - 0x14b20];
    f32 field_0x14b80;
    u32 role;  // 0x14b84

    bool TimerRunning() const {
        return (timer >= 0.0f) & (timer < g_tunable_char_class_chozo_robot_soldier_ai_component.fTimeToChargeBeam);
    }
    bool TimerDone() const { return timer >= g_tunable_char_class_chozo_robot_soldier_ai_component.fTimeToChargeBeam; }
    bool TimerStarted() const { return TimerRunning() | TimerDone(); }
};
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l470cac, role) == 0x14b84, "layout");

extern char g_unk_71726cca00[] __attribute__((visibility("hidden")));

struct UnkRobotSoldierAI_ovb0002;
bool fn_7100474b20(UnkRobotSoldierAI_ovb0002* self);

static inline UnkManager_71726af468* Manager_l470cac() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

// Whether the manager's current actor is this soldier's.
static inline bool IsCurrent(UnkRobotSoldierAI_l470cac* self) {
    return reinterpret_cast<UnkManagerView_l470cac*>(Manager_l470cac())->IsCurrent(self->owner);
}

static inline bool TargetIsBusy(UnkActor* target) {
    return target && target->field_0x208 && fn_71009e12d0(target->field_0x208);
}

// As fn_7100474ae0: whether the owner's target has a +0x208 object whose count is above 1.
static inline bool TargetHasMany(UnkRobotSoldierAI_l470cac* self) {
    UnkActor* target = fn_7100d7c990(self->owner);
    return target && target->field_0x208 && fn_71009e8590(static_cast<UnkFlagged*>(target->field_0x208)) > 1;
}

u32 fn_7100470cac(UnkRobotSoldierAI_l470cac* self) {
    if (!IsCurrent(self))
        return 1;
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkSoldierList_l470cac* soldiers = reinterpret_cast<UnkSoldierList_l470cac*>(
        fn_7100de94cc(g_unk_7101d47310, reinterpret_cast<const u64*>(g_unk_71726cca00)));

    if (soldiers->count >= 2 && IsCurrent(self)) {
        if (self->TimerStarted())
            return 1;
        if (!self->field_0x19c0)
            return 1;
        if (TargetIsBusy(target) && !self->field_0x3f)
            return 1;
        return TargetHasMany(self);
    }

    if (fn_7100474b20(reinterpret_cast<UnkRobotSoldierAI_ovb0002*>(self)))
        return 1;
    if (self->TimerStarted())
        return 1;
    if (TargetIsBusy(target) && !self->field_0x3f)
        return 1;
    bool any_busy = false;
    for (UnkSoldierEntry_l470cac* entry : *soldiers) {
        const bool busy = fn_71011057fc(entry ? entry->ai : nullptr);
        any_busy |= busy;
        if (busy)
            break;
    }
    if (any_busy)
        return 0;
    if (!self->field_0x19c0)
        return 1;
    if (self->role == 0) {
        if (self->field_0x14b80 > 4.0f && !self->field_0x3f)
            return 1;
        if (TargetHasMany(self))
            return 1;
    }
    return self->role;
}
