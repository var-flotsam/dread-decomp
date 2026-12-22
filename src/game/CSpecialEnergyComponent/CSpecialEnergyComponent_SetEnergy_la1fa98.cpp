// CSpecialEnergyComponent unit (tools/tu_map.py): fn_7100a1fa98 sets the special energy (clamped to the
// maximum, nothing under 0.5), refilling from the game manager's reserve when it runs out, writes it to the
// inventory, tells the listeners and plays the "full" timeline entry when it fills up. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/DeferredSet.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/CSpecialEnergyComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;

struct CAbilityComponent;
void fn_7100301810(CAbilityComponent* self, float dt);
char* fn_7100f10af8(char* p0);

extern const u64 g_unk_710164b508;

// What the energy listeners receive: the energy, its maximum and a flag.
struct UnkSpecialEnergyEvent_ovb0043 {
    f32 energy;
    f32 max;
    bool field_0x8;
};

void fn_7100a20438(DeferredSet<DeferredCallback<UnkSpecialEnergyEvent_ovb0043>>* s,
                   const UnkSpecialEnergyEvent_ovb0043* event);

// The game manager's energy reserve at +0x1b8.
struct UnkEnergyReserve_la1fa98 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual f32 Take();
    virtual bool HasAny();
};

struct UnkGameManager_la1fa98 {
    u8 pad_0x0[0x1b8];
    UnkEnergyReserve_la1fa98 reserve;
    u8 pad_0x1c0[0x28];
    bool field_0x1e8;
};

struct UnkHud_la1fa98 {
    u8 pad_0x0[0x234];
    bool field_0x234;
};

struct UnkEnergyActor_la1fa98 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;
    u8 pad_0x278[0x68];
    CAbilityComponent* ability;
    UnkTimelineComponent* timeline;
};
static_assert(__builtin_offsetof(UnkEnergyActor_la1fa98, timeline) == 0x2e8, "");

struct UnkSpecialEnergyComponent_la1fa98 {
    u8 pad_0x0[0x30];
    UnkEnergyActor_la1fa98* actor;
    u8 pad_0x38[0x8];
    f32 max;
    f32 energy;
    u8 pad_0x48[0x4];
    f32 field_0x4c;
    u8 pad_0x50[0x8];
    DeferredSet<DeferredCallback<UnkSpecialEnergyEvent_ovb0043>> listeners;
};
static_assert(__builtin_offsetof(UnkSpecialEnergyComponent_la1fa98, listeners) == 0x58, "");

static inline const CGameBBPropID& ItemId_la1fa98(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline bool IsPlaying_la1fa98(UnkTimelineComponent* timeline, u64 id) {
    return fn_7100a2be94(timeline, &id);
}

static inline bool IsSame_la1fa98(f32 a, f32 b) {
    return b - 1e-05f <= a && b + 1e-05f >= a;
}

static inline bool IsNear_la1fa98(f32 value, f32 target) {
    return target >= value - 0.001f && target <= value + 0.001f;
}

void fn_7100a1fa98(UnkLifeComponent* life, bool notify, bool effects, f32 value) {
    UnkSpecialEnergyComponent_la1fa98* self = reinterpret_cast<UnkSpecialEnergyComponent_la1fa98*>(life);
    f32 max = self->max;
    f32 previous = self->energy;
    f32 energy = max <= value ? max : value;
    if (value <= 0.0f)
        energy = 0.0f;
    energy = energy < 0.5f ? 0.0f : energy;
    if (IsSame_la1fa98(previous, energy))
        return;

    if (energy < previous)
        self->field_0x4c = 0.0f;

    UnkGameManager_la1fa98* manager = reinterpret_cast<UnkGameManager_la1fa98*>(g_unk_7101d47310);
    UnkEnergyReserve_la1fa98* reserve = &manager->reserve;
    if (energy <= 0.0f && reserve->HasAny() && !manager->field_0x1e8) {
        f32 refill = reserve->Take();
        fn_7100f10af8(reinterpret_cast<char*>(reserve));
        fn_7100a1fa98(life, notify, effects, refill);
    } else {
        self->energy = energy;
        UnkEnergyActor_la1fa98* actor =
            reinterpret_cast<UnkEnergyActor_la1fa98*>(fn_7100dec788(g_unk_7101d47310));
        if (actor || (actor = self->actor)) {
            if (UnkInventory* inventory = actor->inventory)
                fn_7101142a28(inventory, ItemId_la1fa98(g_unk_717275a198), true, true, true, self->energy, 0.0f);
        }
        if (self->actor) {
            if (CAbilityComponent* ability = self->actor->ability)
                fn_7100301810(ability, self->energy);
        }
    }

    {
        UnkSpecialEnergyEvent_ovb0043 event;
        event.energy = self->energy;
        event.max = self->max;
        event.field_0x8 = notify;
        fn_7100a20438(&self->listeners, &event);
    }

    if (previous > 0.0f && effects && IsNear_la1fa98(self->energy, self->max) &&
        !IsNear_la1fa98(previous, self->max)) {
        UnkTimelineComponent* timeline = self->actor->timeline;
        if (timeline && fn_7100a2c13c(timeline, &g_unk_710164b508)) {
            if (!IsPlaying_la1fa98(timeline, 0x7063960bf5e7f4bc) && fn_7100deac84(g_unk_7101d47310) &&
                fn_7100deac84(g_unk_7101d47310)->field_0x2d0 &&
                reinterpret_cast<UnkHud_la1fa98*>(fn_7100deac84(g_unk_7101d47310)->field_0x2d0)->field_0x234) {
                u32 mask = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &g_unk_710164b508, &mask, false, -1.0f);
            }
        }
    }
}
