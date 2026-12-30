// From unit 1734 of tools/tu_map.py (0x7100b91030-0x7100b95bb8, no reflected class; the boss rush
// screens of src/game_s7/fn_7100b921e0.cpp and fn_7100b94320.cpp are in it): the constructor of the
// "BOSSRUSHREWARDS" music trigger (its base, src/game/sound/UnkMusicTrigger.cpp's, names a music
// entry) with a state machine and its three states.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/StateMachine.h"
#include "base/UnkAddState.h"
#include "base/global/CRntString.h"
#include "game/UnkOnOffCurveArray.h"
#include "game/UnkTU1734.h"
#include "game/UnkTU2725.h"
#include "types.h"

using base::global::CRntString;

// The music trigger base as this file sees it (src/game/sound/UnkMusicTrigger.cpp defines it and its
// constructor, fn_7101186780): its vtable, the music entry's name and flags.
struct UnkMusicTrigger;
struct UnkMusicTriggerBase {
    char* vtable;
    CRntString name;  // 0x8
    u32 flags;        // 0x38
    bool field_0x3c;
    u64 field_0x40;
    u64 field_0x48;
};

// The trigger's state machine, at rest.
struct UnkRewardsMachine : base::StateMachine {  // vtable g_unk_7101a9cdc0
    UnkRewardsMachine() {
        owner = nullptr;
        current = nullptr;
        previous = nullptr;
        count = 0;
        pending = 4;
        updating = false;
        field_0xa9 = false;
    }
    ~UnkRewardsMachine() override;
};

// A screen of the boss rush: a state with an empty argument.
struct UnkRewardsStateBase : base::State {  // vtable g_unk_7101a9cd68
    base::reflection::CTypedValue argument;  // 0x18
    void* composition;                       // 0x30

    explicit UnkRewardsStateBase(u32 state_id) {
        machine = nullptr;
        argument.data = nullptr;
        argument.type = nullptr;
        argument.alloc_flags = 2;
        argument.by_reference = 1;
        composition = nullptr;
        id = state_id;
    }
    ~UnkRewardsStateBase() override;
};

struct UnkRewardsState1 : UnkRewardsStateBase {  // vtable g_unk_7101aa0190
    void* objects[10] = {};  // 0x38
    bool field_0x88 = false;
    s32 step = -1;       // 0x8c
    f32 timer = 0.0f;    // 0x90
    UnkRestingOnOffCurve text;  // 0x98

    UnkRewardsState1() : UnkRewardsStateBase(1) {}
    ~UnkRewardsState1() override;
};

struct UnkRewardsState2 : UnkRewardsStateBase {  // vtable g_unk_7101aa01f0
    void* objects[9] = {};  // 0x38
    bool field_0x80 = false;
    s32 step = -1;       // 0x84
    f32 timer = 0.0f;    // 0x88
    UnkRestingOnOffCurve text;  // 0x90

    UnkRewardsState2() : UnkRewardsStateBase(2) {}
    ~UnkRewardsState2() override;
};

struct UnkRewardsState3 : UnkRewardsStateBase {  // vtable g_unk_7101aa0250
    void* objects[11] = {};  // 0x38
    bool field_0x90 = false;
    s32 step = -1;       // 0x94
    f32 timer = 0.0f;    // 0x98
    UnkRestingOnOffCurve text;  // 0xa0
    u16 field_0x178 = 0;
    bool field_0x17a = false;

    UnkRewardsState3() : UnkRewardsStateBase(3) {}
    ~UnkRewardsState3() override;
};

struct UnkBossRushRewards : UnkMusicTriggerBase {
    UnkRewardsMachine machine;  // 0x50
    UnkRewardsState1 state1;    // 0x100
    UnkRewardsState2 state2;    // 0x270
    UnkRewardsState3 state3;    // 0x3d8
};
static_assert(__builtin_offsetof(UnkBossRushRewards, state2) == 0x270, "UnkBossRushRewards layout");
static_assert(__builtin_offsetof(UnkBossRushRewards, state3) == 0x3d8, "UnkBossRushRewards layout");
static_assert(sizeof(UnkBossRushRewards) == 0x558, "UnkBossRushRewards layout");

void fn_7100b91030(UnkBossRushRewards* self) {
    fn_7101186780(reinterpret_cast<UnkMusicTrigger*>(self));
    self->vtable = g_unk_7101aa00d8 + 0x10;
    new (&self->machine) UnkRewardsMachine;
    new (&self->state1) UnkRewardsState1;
    new (&self->state2) UnkRewardsState2;
    new (&self->state3) UnkRewardsState3;
    CRntString_AssignCString(&self->name, "BOSSRUSHREWARDS");
    self->machine.owner = self;
    UnkAddState(&self->machine, &self->state1);
    UnkAddState(&self->machine, &self->state2);
    UnkAddState(&self->machine, &self->state3);
}
