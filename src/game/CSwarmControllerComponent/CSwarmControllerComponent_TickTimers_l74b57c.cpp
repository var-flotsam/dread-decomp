// CSwarmControllerComponent's unit: counts down the timer of every active member of one swarm group by `dt`,
// and hands each member whose timer runs out to fn_710074b680.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1159.h"
#include "types.h"

// A swarm member as this function sees it: its countdown timer.
struct UnkSwarmMember_l74b57c {
    u8 pad_0x0[0x154];
    f32 timer;  // 0x154
};

// One group of swarm members (0x148 bytes).
struct UnkSwarmGroup_l74b57c {
    u8 pad_0x0[0x24];
    bool enabled;  // 0x24
    u8 pad_0x25[0x93];
    UnkSwarmMember_l74b57c** members;  // 0xb8
    u32 memberCount;                    // 0xc0
    u8 pad_0xc4[0x84];
};
static_assert(sizeof(UnkSwarmGroup_l74b57c) == 0x148, "group size");

struct UnkSwarm_l74b57c {
    u8 pad_0x0[0x50];
    UnkSwarmGroup_l74b57c* groups;  // 0x50
    u8 pad_0x58[0xb8];
    s32 groupCount;  // 0x110

    // Whether there is a group i.
    bool Has(s32 i) const { return i < groupCount && groups; }
};

struct UnkSwarmRef_l74b57c {
    u8 pad_0x0[0x10];
    UnkSwarm_l74b57c* swarm;  // 0x10
};

struct UnkSwarmParams_l74b57c {
    u8 pad_0x0[0xf0];
    f32 rateA;  // 0xf0
    f32 rateB;  // 0xf4
};

struct UnkSwarmController_l74b57c {
    u8 pad_0x0[0xe8];
    UnkSwarmRef_l74b57c* ref;  // 0xe8
    u8 pad_0xf0[0xf0];
    UnkSwarmParams_l74b57c* params;  // 0x1e0

    UnkSwarm_l74b57c* Swarm() { return ref ? ref->swarm : nullptr; }
};

// Whether the timers of `group` run at this rate.
static inline bool Ticks(f32 rate, const UnkSwarmGroup_l74b57c& group) {
    return rate > 0.0f && group.enabled;
}

void fn_710074b57c(UnkSwarmController_l74b57c* self, f32 dt, s32 index) {
    UnkSwarm_l74b57c* swarm = self->Swarm();
    if (!swarm->Has(index) || !(self->params->rateA > 0.0f))
        return;
    if (!Ticks(self->params->rateB, swarm->groups[index]))
        return;
    UnkSwarmGroup_l74b57c* group = &swarm->groups[index];
    for (u64 i = 0; i < group->memberCount; ++i) {
        UnkSwarmMember_l74b57c* member = group->members[i];
        if (!fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(member)))
            continue;
        f32 before = member->timer;
        member->timer = before - dt;
        if (before > 0.0f && member->timer <= 0.0f)
            fn_710074b680(self, member, nullptr, false);
    }
}
