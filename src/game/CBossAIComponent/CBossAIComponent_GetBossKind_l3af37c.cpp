// CBossAIComponent's unit (tools/tu_map.py unit 549): works out which boss (or boss variant) the owner's AI
// component (+0x30, +0x240) is, from its reflected class and the given spawn point's id; -1 when none. With
// `any`, a variant counts whatever its state is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU695.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

// The spawn point ids that tell the variants apart.
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bc5c0;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bc5d8;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bc5e0;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bc5e8;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bc5f0;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bc5f8;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bc608;

struct UnkBossLink_l3af37c {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkBossOwner_l3af37c {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x398 - 0x248];
    UnkBossLink_l3af37c* spawn;  // 0x398
};

struct UnkBossAIComponent;

struct UnkBossAI_l3af37c {
    u8 pad_0x0[0x30];
    UnkBossOwner_l3af37c* owner;  // 0x30
};

// The Chozo warriors' AI components, by class.
struct UnkWarriorAI_l3af37c : ReflectedObject {};        // CChozoWarriorAIComponent
struct UnkWarriorXAI_l3af37c : ReflectedObject {};       // CChozoWarriorXAIComponent
struct UnkWarriorEliteAI_l3af37c : ReflectedObject {};   // CChozoWarriorEliteAIComponent
struct UnkWarriorXEliteAI_l3af37c : ReflectedObject {};  // CChozoWarriorXEliteAIComponent

enum UnkBossKind_l3af37c : s32 {
    kNone = -1,
    kScorpius,
    kKraid,
    kHydrogiga,
    kCooldownX,
    kChozoCommander,
    kChozoWarriorElite,
    kChozoWarrior6,
    kChozoWarrior7,
    kChozoWarrior8,
    kChozoWarrior9,
    kRobotSoldier10,
    kRobotSoldier11,
    kRobotSoldier12,
    kRobotSoldier13,
    kQuetzoaX,
    kGoliathX,
};

template <const CClass* (*GetClass)()>
static inline bool IsA_l3af37c(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), GetClass());
}

template <class T, const CClass* (*GetClass)()>
static inline T* As_l3af37c(ReflectedObject* object) {
    return IsA_l3af37c<GetClass>(object) ? static_cast<T*>(object) : nullptr;
}

static inline UnkManager_71726af468* Manager_l3af37c() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return g_unk_71726af468;
}

// What the manager's member at +0x228 answers (in UnkManager_71726af468's padding).
static inline bool IsManagerSet_l3af37c() {
    return fn_7100475530(reinterpret_cast<char*>(Manager_l3af37c()->pad_0x138 + (0x228 - 0x138)));
}

s64 fn_71003af37c(UnkBossAIComponent* component, CStrId id, bool any) {
    auto* self = reinterpret_cast<UnkBossAI_l3af37c*>(component);
    s32 kind = IsA_l3af37c<fn_7100690c74>(self->owner->ai) ? kScorpius : kNone;  // CScorpiusAIComponent
    if (As_l3af37c<ReflectedObject, fn_71005fac74>(self->owner->ai))  // CKraidAIComponent
        kind = kKraid;
    if (As_l3af37c<ReflectedObject, fn_71005ba098>(self->owner->ai))  // CHydrogigaAIComponent
        kind = kHydrogiga;
    if (As_l3af37c<ReflectedObject, fn_71004cf318>(self->owner->ai))  // CCooldownXBossAIComponent
        kind = kCooldownX;
    if (As_l3af37c<ReflectedObject, fn_710044e708>(self->owner->ai))  // CChozoCommanderAIComponent
        kind = kChozoCommander;

    UnkWarriorXAI_l3af37c* warrior_x = As_l3af37c<UnkWarriorXAI_l3af37c, fn_710048db44>(self->owner->ai);
    UnkWarriorAI_l3af37c* warrior = As_l3af37c<UnkWarriorAI_l3af37c, fn_7100497f2c>(self->owner->ai);
    if ((any && (warrior_x || warrior)) || (!any && warrior_x)) {
        if (id == g_unk_71726bc5e0)
            kind = kChozoWarrior6;
        else if (id == g_unk_71726bc5e8)
            kind = kChozoWarrior7;
        else if (id == g_unk_71726bc5c0)
            kind = kChozoWarrior8;
        else if (id == g_unk_71726bc5f8)
            kind = kChozoWarrior9;
    }

    UnkWarriorXEliteAI_l3af37c* elite_x = As_l3af37c<UnkWarriorXEliteAI_l3af37c, fn_710047aa94>(self->owner->ai);
    UnkWarriorEliteAI_l3af37c* elite = As_l3af37c<UnkWarriorEliteAI_l3af37c, fn_710047a224>(self->owner->ai);
    if ((any && (elite_x || elite)) || (!any && elite_x))
        kind = kChozoWarriorElite;

    if (IsA_l3af37c<fn_710046ea2c>(self->owner->ai)) {  // CChozoRobotSoldierAIComponent
        if (id == g_unk_71726bc5e0) {
            kind = kRobotSoldier10;
        } else if (id == g_unk_71726bc5f0) {
            UnkBossLink_l3af37c* spawn = self->owner->spawn;
            if (*CSpawnPointComponent_GetField0x60TargetId(spawn ? spawn->field_0x10 : nullptr) == g_unk_71726bc608) {
                if (any)
                    kind = kRobotSoldier12;
                else
                    kind = IsManagerSet_l3af37c() ? kind : kRobotSoldier12;
            } else {
                kind = kRobotSoldier11;
            }
        } else if (id == g_unk_71726bc5d8) {
            if (any)
                kind = kRobotSoldier13;
            else
                kind = IsManagerSet_l3af37c() ? kind : kRobotSoldier13;
        }
    }

    if (IsA_l3af37c<fn_710063efe4>(self->owner->ai))  // CQuetzoaXAIComponent
        kind = kQuetzoaX;
    if (IsA_l3af37c<fn_7100587ee4>(self->owner->ai))  // CGoliathXAIComponent
        kind = kGoliathX;
    return kind;
}
