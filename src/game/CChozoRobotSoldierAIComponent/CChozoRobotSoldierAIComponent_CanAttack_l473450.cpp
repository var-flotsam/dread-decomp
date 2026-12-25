// CChozoRobotSoldierAIComponent's unit: whether this robot soldier may start its attack timer: its owner, the
// tuning's switch or its own flag, the distance and the last attack allow it, no other soldier's attack is under
// way, and it is alone or not the one the manager holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttackComponent.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkActorLife_l473450 {
    u8 pad_0x0[0x70];
    s32 state;
};

// The manager's view this function needs: its current actor.
struct UnkManagerView_l473450 {
    u8 pad_0x0[0x2a0];
    UnkActor* actor;

    bool IsCurrent(const UnkActor* other) const { return actor == other; }
};

// An attack started before.
struct UnkAttackHistoryNode_l473450 {
    u8 pad_0x0[0x8];
    const void* attack;
};

struct UnkRobotSoldierAI_l473450 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x1124 - 0x38];
    f32 distance;  // 0x1124
    u8 pad_0x1128[0x1170 - 0x1128];
    u32 history_count;                          // 0x1170
    UnkAttackHistoryNode_l473450* last_attack;  // 0x1178
    u8 pad_0x1180[0x149a8 - 0x1180];
    u8 cannon_shot[0x14b18 - 0x149a8];  // 0x149a8
    f32 countdown;                      // 0x14b18
    f32 timer;                          // 0x14b1c, negative when stopped
    u8 pad_0x14b20[0x27790 - 0x14b20];
    bool field_0x27790;

    // As fn_7100472fa4.
    bool TimerRunning() const {
        return (timer >= 0.0f) & (timer < g_tunable_char_class_chozo_robot_soldier_ai_component.fTimeToChargeBeam);
    }
};
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l473450, field_0x27790) == 0x27790, "layout");

struct UnkSoldierEntry_l473450 {
    u8 pad_0x0[0x10];
    UnkRobotSoldierAI_l473450* ai;
};

struct UnkSoldierList_l473450 {
    UnkSoldierEntry_l473450** data;
    u32 count;

    UnkSoldierEntry_l473450** begin() { return data; }
    UnkSoldierEntry_l473450** end() { return data + count; }
};

extern char g_unk_71726cca00[] __attribute__((visibility("hidden")));

static inline UnkSoldierList_l473450* Soldiers_l473450() {
    return reinterpret_cast<UnkSoldierList_l473450*>(
        fn_7100de94cc(g_unk_7101d47310, reinterpret_cast<const u64*>(g_unk_71726cca00)));
}

static inline UnkManagerView_l473450* Manager_l473450() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return reinterpret_cast<UnkManagerView_l473450*>(g_unk_71726af468);
}

static inline bool IsLifeState2(UnkActor* owner) {
    auto* life = static_cast<UnkActorLife_l473450*>(owner->field_0x1b8);
    return life && life->state == 2;
}

bool fn_7100473450(UnkRobotSoldierAI_l473450* self) {
    bool ready = !IsLifeState2(self->owner);
    if (ready && !g_tunable_char_class_chozo_robot_soldier_ai_component.bAllCanUseChargeBeam)
        ready = self->field_0x27790;
    if (!ready)
        return false;
    if (self->owner->field_0x258 && fn_7101136308(self->owner->field_0x258))
        return false;

    if (self->countdown > -1.0f && !(self->distance > 0.5f))
        return false;
    if (self->distance < 1.5f && self->history_count != 0 && self->last_attack->attack == self->cannon_shot)
        return false;

    for (UnkSoldierEntry_l473450* entry : *Soldiers_l473450()) {
        UnkRobotSoldierAI_l473450* other = entry ? entry->ai : nullptr;
        if (other == self)
            continue;
        if (other->TimerRunning() ||
            other->timer >= g_tunable_char_class_chozo_robot_soldier_ai_component.fTimeToChargeBeam ||
            fn_71011057fc(reinterpret_cast<UnkRobotSoldierAI_A2_b69*>(other)))
            return false;
    }
    if (Soldiers_l473450()->count >= 2)
        return !Manager_l473450()->IsCurrent(self->owner);
    return true;
}
