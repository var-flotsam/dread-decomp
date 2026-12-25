// CBossAIComponent unit: the step after the base one (fn_7100369650). Unless the settings say otherwise,
// stores the positions of the two named landmarks, then reads the linked boss's blackboard flag named
// after its actor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CLandmarkComponent.h"
#include "game/CLifeComponent.h"
#include "game/CScenario.h"
#include "game/UnkActor.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkBossAI_l3b0754.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkLifeHolder.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

// The component as src/game/CCoreXAIComponent/CCoreXAIComponent_Start_A2_b73.cpp, a caller, defines it.
struct UnkCoreXLink_A2_b73 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkCoreXState_A2_b73 {
    f32 field_0x0[4];
    CVector3D field_0x10;
    u8 pad_0x1c[0x14];
    UnkCoreXLink_A2_b73 link;  // 0x30
    UnkWeakRef handle;     // 0x48
};

struct UnkCoreXAI_A2_b73 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x14970];
    UnkCoreXState_A2_b73 state;  // 0x149a8
};

struct UnkBossLinkedActor_l3b0300 {
    u8 pad_0x0[0x30];
    CStrId name;
};

struct UnkBossLinkTarget_l3b0300 : base::RefCounted {
    UnkBossLinkedActor_l3b0300* actor;  // 0x10
};

// The boss object: a link to an actor at +0x68, resolved on first use.
struct UnkBossObject_l3b0300 {
    u8 pad_0x0[0x68];
    u8 callbacks[0x28];  // 0x68
    u32 state;           // 0x90
    u8 pad_0x94[0x4];
    base::CountedRef handle;  // 0x98
};
static_assert(__builtin_offsetof(UnkBossObject_l3b0300, handle) == 0x98, "layout");

// The two landmarks by name, and where each was found.
struct UnkBossLandmarks_l3acb5c {
    CStrId first;
    CStrId second;
    u8 pad_0x10[0x4];
    bool first_found;
    base::math::Vector3 first_position;
    bool second_found;
    base::math::Vector3 second_position;
};

static void LocateLandmarks_l3acb5c(UnkBossLandmarks_l3acb5c* landmarks) {
    if (landmarks->first.data != &g_string_pool->empty) {
        if (UnkLuaNode_b0160* node = CLandmarkComponent_FindById(&landmarks->first)) {
            landmarks->first_found = true;
            landmarks->first_position = fn_71008a32f8(node);
        }
    }
    if (landmarks->second.data != &g_string_pool->empty) {
        if (UnkLuaNode_b0160* node = CLandmarkComponent_FindById(&landmarks->second)) {
            landmarks->second_found = true;
            landmarks->second_position = fn_71008a32f8(node);
        }
    }
}

struct UnkBossAI_l3acb5c {
    u8 pad_0x0[0x30];
    UnkBossActor_l3b0754* owner;  // 0x30
    u8 pad_0x38[0x146f0 - 0x38];
    UnkBossLandmarks_l3acb5c landmarks;  // 0x146f0
    u8 pad_0x14724[0x14808 - 0x14728];
    bool field_0x14808;
    u8 pad_0x14809[0x14908 - 0x14809];
    UnkBossSettings_l3b0754* settings;  // 0x14908
};
static_assert(__builtin_offsetof(UnkBossAI_l3acb5c, field_0x14808) == 0x14808, "layout");
static_assert(__builtin_offsetof(UnkBossAI_l3acb5c, settings) == 0x14908, "layout");

static inline UnkSubId_7100fc4b34 SubId(const CStrId& name) {
    UnkQualifiedName* qualified = reinterpret_cast<UnkQualifiedName*>(g_unk_7172759848.field_0x10);
    if (!qualified->str || !qualified->str[0])
        fn_7100ae9d7c(qualified, reinterpret_cast<GameBBPropDef*>(&g_unk_7172759848), base::global::CStrId::Empty());
    return fn_71003327a4(qualified, &name);
}

void fn_71003acb5c(UnkCoreXAI_A2_b73* self_) {
    UnkBossAI_l3acb5c* self = reinterpret_cast<UnkBossAI_l3acb5c*>(self_);
    fn_7100369650(reinterpret_cast<char*>(self));
    if (self->settings->field_0x50c)
        return;
    UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
    if (scenario)
        LocateLandmarks_l3acb5c(&self->landmarks);
    UnkLifeHolder* holder = self->owner->holder;
    if (!holder)
        return;
    UnkBossObject_l3b0300* boss = nullptr;
    if (holder->handle)
        boss = reinterpret_cast<UnkBossObject_l3b0300*>(holder->handle->target);
    if (!boss) {
        fn_710115fe20(holder);
        if (!holder->handle)
            return;
        boss = reinterpret_cast<UnkBossObject_l3b0300*>(holder->handle->target);
        if (!boss)
            return;
    }
    if (boss->state == 1) {
        {
            UnkRefPtr ref = fn_710023b580(boss->callbacks);
            fn_7100234f78(&boss->handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        boss->state = 2;
    }
    if (!boss->handle.ptr)
        return;
    UnkBossLinkedActor_l3b0300* actor = static_cast<UnkBossLinkTarget_l3b0300*>(boss->handle.ptr)->actor;
    if (!actor)
        return;
    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
    CStrId section_id = fn_71011a2fbc(scenario);
    UnkSubId_7100fc4b34 key = SubId(actor->name);
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, section_id))
        fn_710006d11c(section, &key.id, &self->field_0x14808);
}
