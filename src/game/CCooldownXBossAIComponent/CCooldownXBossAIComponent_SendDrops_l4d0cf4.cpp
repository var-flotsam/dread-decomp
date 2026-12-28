// CCooldownXBossAIComponent's unit (tools/tu_map.py unit 754): sends the owner's animation the action that goes
// with each lava drop: the start or the stop of a held one, picked by its kind's value in the current phase (or in
// the component's own values), and the idle one of a free one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCooldownXBossAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::reflection::ReflectedObject;

// The values the actions are picked by, one per kind of drop.
struct UnkDropValues_l4d0cf4 {
    u8 pad_0x0[0x8];
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
};

struct UnkLavaDropsAttack_l4d0cf4;
// The attack's values in a phase.
UnkDropValues_l4d0cf4* fn_71004ae918(UnkLavaDropsAttack_l4d0cf4* attack, u32 phase);

struct UnkDropHandle_l4d0cf4 {
    u8 pad_0x0[0x10];
    UnkEntityState* target;  // 0x10
};

struct UnkDrop_l4d0cf4 {
    StringPoolEntry* kind;  // 0x0
    u8 pad_0x8[0x28];
    UnkDropHandle_l4d0cf4* handle;  // 0x30
    u8 pad_0x38[0x8];

    UnkEntityState* Target() const { return handle ? handle->target : nullptr; }
};
static_assert(sizeof(UnkDrop_l4d0cf4) == 0x40, "layout");

struct UnkDropList_l4d0cf4 {
    UnkDrop_l4d0cf4* items;
    u8 pad_0x8[0x8];
    u32 count;  // 0x10

    UnkDrop_l4d0cf4* begin() { return items; }
    UnkDrop_l4d0cf4* end() { return items + count; }
};

// The state of the lava drops.
struct UnkDropsState_l4d0cf4 {
    ReflectedObject* attack;  // 0x0
    u8 pad_0x8[0x2e8 - 0x8];
    UnkDropValues_l4d0cf4 values;  // 0x2e8
    u8 pad_0x300[0x508 - 0x300];
    UnkDropList_l4d0cf4 drops;  // 0x508
    u8 pad_0x520[0x600 - 0x520];
    u32 phase;  // 0x600

    // The attack, when it is the lava drops' one.
    UnkLavaDropsAttack_l4d0cf4* Attack() const {
        ReflectedObject* object = attack;
        if (object && !fn_710009d50c(object->refl_GetDynamicClass(), fn_71004add20()))
            object = nullptr;
        return reinterpret_cast<UnkLavaDropsAttack_l4d0cf4*>(object);
    }
};
static_assert(__builtin_offsetof(UnkDropsState_l4d0cf4, phase) == 0x600, "layout");

// The component as CCooldownXBossAIComponent_Phases_ovb0088.cpp lays it out.
struct UnkShakernautCtrl_b53;
struct UnkCommanderPlayer_b67a2;

struct UnkCooldownXMsgTarget_ovb0088 {
    u8 pad_0x0[0x10];
    UnkEntityState* state;  // 0x10
};

struct UnkCooldownXMsgEntry_ovb0088 {
    u8 pad_0x0[0x30];
    UnkCooldownXMsgTarget_ovb0088* target;  // 0x30
    u8 pad_0x38[0x8];
};

struct UnkCooldownXMsgOwner_ovb0088 {
    u8 pad_0x0[0x220];
    UnkShakernautCtrl_b53* ctrl;  // 0x220
    u8 pad_0x228[0x50];
    UnkCommanderPlayer_b67a2* player;  // 0x278
};

struct UnkCooldownXMsgAI_ovb0088 {
    u8 pad_0x0[0x30];
    UnkCooldownXMsgOwner_ovb0088* owner;  // 0x30
    u8 pad_0x38[0x15130 - 0x38];
    u8 entry_0x15130[0x15654 - 0x15130];
    bool pending;  // 0x15654
    UnkCooldownXMsgEntry_ovb0088* entries __attribute__((packed, aligned(4)));  // 0x15658
    u8 pad_0x15660[8];
    u32 count;  // 0x15668
};
static_assert(__builtin_offsetof(UnkCooldownXMsgAI_ovb0088, count) == 0x15668, "layout");

// The drops' state, at +0x15150.
static inline UnkDropsState_l4d0cf4* DropsState_l4d0cf4(UnkCooldownXMsgAI_ovb0088* self) {
    return reinterpret_cast<UnkDropsState_l4d0cf4*>(&self->entry_0x15130[0x20]);
}

static inline u64 StartAction_l4d0cf4(const UnkDrop_l4d0cf4& drop, const UnkDropValues_l4d0cf4& values) {
    switch (drop.kind->Key()) {
    case 0xfc0afa18dd48957d:
        return values.field_0xc == 0 ? 0x24ee350753db2065 : 0xd0c6b6ef1a578c3f;
    case 0x913c5999cc2002f8:
        return values.field_0x8 == 0 ? 0x6a451c31f608596c : 0x975e0dea118fa629;
    case 0x8b59361142c681d2:
        return values.field_0x10 == 0 ? 0x3ccbb712f3eaecdc : 0x907e08f33fe6edde;
    case 0x8bb4f4733ec20d8c:
        return values.field_0x14 == 0 ? 0x53e7a5c0872bd9e5 : 0x491bb6ef82cca89c;
    default:
        return ~0ull;
    }
}

static inline u64 StopAction_l4d0cf4(u64 kind, const UnkDropValues_l4d0cf4& values) {
    switch (kind) {
    case 0xfc0afa18dd48957d:
        return values.field_0xc == 0 ? 0x55c716e30c3d52b3 : 0xa1ef950b45b1fee9;
    case 0x913c5999cc2002f8:
        return values.field_0x8 == 0 ? 0xe80b7f59a52d90be : 0x15106e8242aa6ffb;
    case 0x8b59361142c681d2:
        return values.field_0x10 == 0 ? 0x188c12415e8e87e4 : 0xb439ada0928286e6;
    case 0x8bb4f4733ec20d8c:
        return values.field_0x14 == 0 ? 0x0c83a45759cc2f55 : 0x167fb7785c2b5e2c;
    default:
        return ~0ull;
    }
}

static inline u64 IdleAction_l4d0cf4(u64 kind) {
    switch (kind) {
    case 0xfc0afa18dd48957d:
        return 0x7a34fff137d4cc58;
    default:
        return ~0ull;
    case 0x8bb4f4733ec20d8c:
        return 0xea4a9471812cc1e8;
    case 0x8b59361142c681d2:
        return 0x61f15a67eb180d8f;
    case 0x913c5999cc2002f8:
        return 0xf2e92c6f4debeb35;
    }
}

void fn_71004d0cf4(UnkCooldownXMsgAI_ovb0088* self, bool start, bool own) {
    UnkShakernautCtrl_b53* animation = self->owner->ctrl;
    if (!animation)
        return;
    UnkDropsState_l4d0cf4* state = DropsState_l4d0cf4(self);
    for (UnkDrop_l4d0cf4& drop : state->drops) {
        UnkEntityState* target = drop.Target();
        if (start) {
            if (target) {
                u64 action = StartAction_l4d0cf4(drop, *fn_71004ae918(state->Attack(), state->phase));
                UnkSendAction(animation, action, drop.kind->Key(), 1, base::global::timeline::AllLayers().bits);
            }
        } else if (target) {
            u64 kind;
            u64 action;
            if (own) {
                kind = drop.kind->Key();
                action = StopAction_l4d0cf4(kind, state->values);
            } else {
                const UnkDropValues_l4d0cf4* values = fn_71004ae918(state->Attack(), state->phase);
                kind = drop.kind->Key();
                action = StopAction_l4d0cf4(kind, *values);
            }
            UnkSendAction(animation, action, kind, 1, base::global::timeline::AllLayers().bits);
            fn_7100232864(drop.Target(), false);
        } else {
            u64 kind = drop.kind->Key();
            u64 action = IdleAction_l4d0cf4(kind);
            UnkSendAction(animation, action, kind, 1, base::global::timeline::AllLayers().bits);
        }
    }
}
