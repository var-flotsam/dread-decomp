// CBossAIComponent unit: resolves the boss object the owner's life holder refers to, resolves its linked
// actor, and stores true under that actor's name in "aBossDiscovered" in the current scenario's section of
// each of the game manager's three blackboards; then sets a flag on the component. Names and layouts are
// placeholders.
#include "base/UnkRefHandle.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CLifeComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkLifeHolder.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

extern UnkPropertyEx<0x160> g_unk_7172759848;

struct UnkBossLinkedActor_l3b0300 {
    u8 pad_0x0[0x30];
    CStrId name;
};

struct UnkBossLinkTarget_l3b0300 : base::UnkRefCounted {
    UnkBossLinkedActor_l3b0300* actor;  // 0x10
};

// The boss object: a link to an actor at +0x68, resolved on first use.
struct UnkBossObject_l3b0300 {
    u8 pad_0x0[0x68];
    u8 callbacks[0x28];  // 0x68
    u32 state;           // 0x90
    u8 pad_0x94[0x4];
    base::UnkRefHandle handle;  // 0x98
};
static_assert(__builtin_offsetof(UnkBossObject_l3b0300, handle) == 0x98, "layout");

struct UnkBossOwner_l3b0300 {
    u8 pad_0x0[0x1b8];
    UnkLifeHolder* holder;  // 0x1b8
};

struct UnkBossAI_l3b0300 {
    u8 pad_0x0[0x30];
    UnkBossOwner_l3b0300* owner;  // 0x30
    u8 pad_0x38[0x14808 - 0x38];
    bool field_0x14808;
};
static_assert(__builtin_offsetof(UnkBossAI_l3b0300, field_0x14808) == 0x14808, "layout");

// The game manager's three blackboards.
struct UnkManagerBlackboards_l3b0300 {
    u8 pad_0x0[0x608];
    UnkGameManagerSub_0x608* scenario;  // 0x608
    u8 pad_0x610[0x968 - 0x610];
    CBlackboard first;  // 0x968
    u8 pad_0xa58[0xab0 - 0xa58];
    CBlackboard second;  // 0xab0
    u8 pad_0xba0[0xd40 - 0xba0];
    CBlackboard third;  // 0xd40
};
static_assert(__builtin_offsetof(UnkManagerBlackboards_l3b0300, second) == 0xab0, "layout");

static inline UnkSubId_7100fc4b34 SubId(const CStrId& name) {
    UnkQualifiedName* qualified = reinterpret_cast<UnkQualifiedName*>(g_unk_7172759848.field_0x10);
    if (!qualified->str || !qualified->str[0])
        fn_7100ae9d7c(qualified, reinterpret_cast<GameBBPropDef*>(&g_unk_7172759848), base::global::CStrId::Empty());
    return fn_71003327a4(qualified, &name);
}

void fn_71003b0300(UnkBossAI_l3b0300* self) {
    UnkLifeHolder* holder = self->owner->holder;
    if (!holder)
        return;
    if (!holder->handle || !holder->handle->target) {
        fn_710115fe20(holder);
        if (!holder->handle || !holder->handle->target)
            return;
    }
    UnkBossObject_l3b0300* boss = reinterpret_cast<UnkBossObject_l3b0300*>(holder->handle->target);
    if (boss->state == 1) {
        {
            UnkRefPtr ref = fn_710023b580(boss->callbacks);
            fn_7100234f78(&boss->handle, reinterpret_cast<const base::UnkRefHandle*>(&ref));
        }
        boss->state = 2;
    }
    if (!boss->handle.ptr)
        return;
    UnkBossLinkedActor_l3b0300* actor = static_cast<UnkBossLinkTarget_l3b0300*>(boss->handle.ptr)->actor;
    if (!actor)
        return;
    UnkGameManagerSub_0x608* scenario = reinterpret_cast<UnkManagerBlackboards_l3b0300*>(g_unk_7101d47310)->scenario;
    {
        UnkManagerBlackboards_l3b0300* manager = reinterpret_cast<UnkManagerBlackboards_l3b0300*>(g_unk_7101d47310);
        UnkTypedValue v;
        CBlackboard& blackboard = manager->first;
        CStrId section_id = fn_71011a2fbc(scenario);
        UnkSubId_7100fc4b34 key = SubId(actor->name);
        bool value = true;
        if (CBlackboard::CSection* s = fn_71010472e0(&blackboard, section_id)) {
            if (!blackboard.field_0xe8) {
                v.type = base::reflection::ValueType<bool>();
                v.value = &value;
                fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&key.id), &v);
            }
        }
    }
    {
        UnkManagerBlackboards_l3b0300* manager = reinterpret_cast<UnkManagerBlackboards_l3b0300*>(g_unk_7101d47310);
        UnkTypedValue v;
        CBlackboard& blackboard = manager->second;
        CStrId section_id = fn_71011a2fbc(scenario);
        UnkSubId_7100fc4b34 key = SubId(actor->name);
        bool value = true;
        if (CBlackboard::CSection* s = fn_71010472e0(&blackboard, section_id)) {
            if (!blackboard.field_0xe8) {
                v.type = base::reflection::ValueType<bool>();
                v.value = &value;
                fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&key.id), &v);
            }
        }
    }
    {
        UnkManagerBlackboards_l3b0300* manager = reinterpret_cast<UnkManagerBlackboards_l3b0300*>(g_unk_7101d47310);
        UnkTypedValue v;
        CBlackboard& blackboard = manager->third;
        CStrId section_id = fn_71011a2fbc(scenario);
        UnkSubId_7100fc4b34 key = SubId(actor->name);
        bool value = true;
        if (CBlackboard::CSection* s = fn_71010472e0(&blackboard, section_id)) {
            if (!blackboard.field_0xe8) {
                v.type = base::reflection::ValueType<bool>();
                v.value = &value;
                fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&key.id), &v);
            }
        }
    }
    self->field_0x14808 = true;
}
