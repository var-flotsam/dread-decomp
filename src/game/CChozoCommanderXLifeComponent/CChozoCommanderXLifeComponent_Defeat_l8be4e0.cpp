// CChozoCommanderXLifeComponent's unit: when the value at +0x26c reached the AI's limit and the flag at +0x268 is
// set, marks the commander defeated, sends the owner's animation an action and marks "<scenario>#<owner name>" in
// the counters singleton; then gives the player back the input, aim keys and hyper beam, sends the player's
// animation an action and spawns the actor of g_unk_71727302b0 there. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CGunComponent.h"
#include "game/CHyperBeamGun.h"
#include "game/CInputComponent.h"
#include "game/CProgressStatsManager/CTunableProgressStatManager.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkPowerUpLifeType_b52.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU437.h"
#include "game/UnkTU57.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypeIdArg;

struct UnkCounters_b0166;
struct UnkAimKeyListOwner;

void fn_71008439f4(ReflectedObject* gun);

struct UnkRefl_fn_71004daf78;
extern template base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_71004daf78>(void*);

extern __attribute__((visibility("hidden"))) char g_unk_71727302a0[];
// The aim key the player's aim lists are switched with.
extern __attribute__((visibility("hidden"))) char g_unk_7172730298[];
// The id of the actor spawned at the player.
extern __attribute__((visibility("hidden"))) CStrId g_unk_71727302b0;

struct UnkCommanderXAI_l8be4e0 {
    u8 pad_0x0[0xa4];
    f32 field_0xa4;
};

struct UnkCommanderXOwner_l8be4e0 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x1e8];
    void* animation;  // 0x220
};

struct UnkCommanderXLife_l8be4e0 {
    u8 pad_0x0[0x30];
    UnkCommanderXOwner_l8be4e0* owner;
    u8 pad_0x38[0x208];
    UnkCommanderXAI_l8be4e0* ai;  // 0x240
    u8 pad_0x248[0x20];
    bool field_0x268;
    f32 field_0x26c;
    bool defeated;  // 0x270
};
static_assert(__builtin_offsetof(UnkCommanderXLife_l8be4e0, field_0x26c) == 0x26c, "layout");

struct UnkCommanderXPlayer_l8be4e0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1d8 - 0x94];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x40];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x80];
    UnkStruct_710083e9d4* guns;  // 0x2a8
    UnkAimKeyListOwner* aim;     // 0x2b0
};
static_assert(__builtin_offsetof(UnkCommanderXPlayer_l8be4e0, input) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkCommanderXPlayer_l8be4e0, aim) == 0x2b0, "layout");

struct UnkCommanderXSpawnAI_l8be4e0 {
    u8 pad_0x0[0x14724];
    u32 state;
};

// The string an id holds, counting the read.
static inline const CRntString& Str(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

static inline CRntString Cat(const CRntString& a, const char* b) { return CRntString_ConcatCString(&a, b); }
static inline CRntString Cat(const CRntString& a, const CRntString& b) { return CRntString_Concat(&a, &b); }

// The counters (created on first use).
static inline UnkCounters_b0166* Counters() {
    u8* counters = g_unk_71726bc558;
    if (!counters) {
        counters = static_cast<u8*>(AllocateObject(0x10, 0x3f));
        fn_7100ec65fc(counters);
        g_unk_71726bc558 = counters;
    }
    return reinterpret_cast<UnkCounters_b0166*>(counters);
}

static inline void Mark(UnkCounters_b0166* counters, const CStrId& name) { fn_7100ec78e8(counters, &name); }

// The player's hyper beam gun, or null.
static inline ReflectedObject* FindGun(UnkStruct_710083e9d4* guns, const CStrId& name) {
    return reinterpret_cast<ReflectedObject*>(fn_710083e9d4(guns, reinterpret_cast<const u64*>(&name), true));
}
static inline bool IsHyperBeam(ReflectedObject* gun) {
    return gun && fn_710009d50c(gun->refl_GetDynamicClass(), fn_71008424e8());
}

// Sends the action `id` under the all-tracks mask with `mode`.
static inline void SendAction(void* target, u64 id, UnkSpawnFlags_le0014c mode, UnkSpawnFlags_le0014c layers,
                              const void* blend) {
    CAnimationComponent_SendActionToTrack(target, id, 0xf4061ff25a2163d6,
                                          reinterpret_cast<UnkReflTypeIdArg*>(&mode), blend,
                                          &g_anim_time_ref_start,
                                          reinterpret_cast<UnkReflTypeIdArg*>(&layers));
}

static inline UnkSpawnFlags_le0014c Flags(u32 bits) { return UnkSpawnFlags_le0014c(bits); }
static inline UnkSpawnFlags_le0014c AllLayerFlags() {
    return UnkSpawnFlags_le0014c(base::global::timeline::AllLayers().bits);
}

// Spawns the actor `id` names; `path` is its string.
static inline UnkActor* Spawn(UnkActorDefFactory* factory, const CRntString& path, CStrId& id, UnkSpawnFlags_le0014c type) {
    return reinterpret_cast<UnkActor*>(
        fn_710119438c(factory, reinterpret_cast<const char*>(&path), &id,
                      reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
}

void fn_71008be4e0(UnkCommanderXLife_l8be4e0* self) {
    if (self->field_0x26c >= self->ai->field_0xa4 && self->field_0x268) {
        self->defeated = true;
        if (void* animation = self->owner->animation)
            SendAction(animation, 0x5656449f3bcd0112, Flags(0x1000), AllLayerFlags(), &g_action_blend_time_default);
        UnkCounters_b0166* counters = Counters();
        Mark(counters,
             CStrId(Cat(Cat(Str(*fn_7100de9bf8(g_unk_7101d47310)), "#"), Str(self->owner->name)), true));
    }

    auto* player = reinterpret_cast<UnkCommanderXPlayer_l8be4e0*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    if (player->input)
        fn_7100872460(player->input, true, false, g_unk_71727302a0);
    if (player->aim) {
        fn_71003448d4(player->aim, false, reinterpret_cast<CStrId*>(g_unk_7172730298));
        fn_71003448ec(player->aim, false, reinterpret_cast<CStrId*>(g_unk_7172730298));
    }
    if (player->guns) {
        ReflectedObject* gun = FindGun(player->guns, CStrId("HyperBeam", true));
        if (IsHyperBeam(gun) && self->defeated)
            fn_7100846e7c(reinterpret_cast<char*>(gun), 0);
    }

    if (void* animation = player->animation) {
        switch (static_cast<int>(self->defeated)) {
            // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
            UnkReflTypeIdArg idle_mode, idle_layers;
            UnkReflTypeIdArg defeat_mode, defeat_layers;
        case 0:
            idle_mode.id = 0;
            idle_layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x054287c91177295f, 0xf4061ff25a2163d6, &idle_mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &idle_layers);
            break;
        default:
            defeat_mode.id = 0;
            defeat_layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x8b433509a5380892, 0xf4061ff25a2163d6, &defeat_mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &defeat_layers);
            break;
        }
    }
    if (player->guns && !fn_710117b348(player->animation, fn_7100c1e458())) {
        ReflectedObject* gun = FindGun(player->guns, CStrId("HyperBeam", true));
        if (IsHyperBeam(gun))
            fn_71008439f4(gun);
    }

    UnkActor* spawned = Spawn(g_unk_71726a0220, Str(g_unk_71727302b0), g_unk_71727302b0, Flags(g_unk_7172a0ba48));
    if (!spawned)
        return;
    auto* ai = reinterpret_cast<UnkCommanderXSpawnAI_l8be4e0*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_71004daf78>(spawned));
    UnkWeakTarget* animation = fn_71007e4924(spawned);
    if (!ai || !animation)
        return;
    ai->state = 4;
    SendAction(animation, 0x8b433509a5380892, Flags(2), AllLayerFlags(), &g_action_blend_time_zero);
    base::math::Vector3 position = player->xform.GetTranslation();
    spawned->vf_0xd0(&position, false);
}
