// Unit 2559: the tooltip conditions that hold now, one bit per ETooltipCond: the items the player owns, the
// cutscenes and rooms on record, the state of the central units and the boss being fought. Names and layouts are
// placeholders, except the conditions' (reflection).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/CMapAcquisitionComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/CUsableComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2559.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU500.h"
#include "game/UnkTU782.h"
#include "reflected/EMapTutoType.h"
#include "reflected/ETooltipCond.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReflectedObject;

extern UnkPropertyEx<> g_unk_71727ca250;  // the tutorials
extern CType g_unk_71727cbbe8;

struct UnkListId_l080ef0;
const CRntVector<UnkListId_l080ef0>* fn_7100e68844();

// The game manager's blackboard at +0xab0.
struct UnkGameManagerBoard_le1a27c {
    u8 pad_0x0[0xab0];
    CBlackboard blackboard;  // 0xab0
};

// A central unit's component and its state.
struct UnkCentralUnitState_le1a27c {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};
struct UnkCentralUnitComponent_le1a27c {
    u8 pad_0x0[0x40];
    UnkCentralUnitState_le1a27c* state;  // 0x40
};

// The team manager's current boss.
struct UnkBossActor_le1a27c {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
};
struct UnkBossHolder_le1a27c {
    u8 pad_0x0[0x10];
    UnkBossActor_le1a27c* actor;  // 0x10
};
struct UnkTeamManager_le1a27c {
    u8 pad_0x0[0x100];
    UnkBossHolder_le1a27c* boss;  // 0x100
};

struct UnkWarriorAI_le1a27c : ReflectedObject {};   // CChozoWarriorAIComponent
struct UnkWarriorXAI_le1a27c : ReflectedObject {};  // CChozoWarriorXAIComponent

// The reflected type of the tutorials read.
struct UnkTutorialsTag_le1a27c;
template <>
struct base::reflection::UnkFieldTraits<UnkTutorialsTag_le1a27c> {
    static const CType* type() { return &g_unk_71727cbbe8; }
};

// The tutorials on record.
struct UnkTutorialList_le1a27c : CRntVector<EMapTutoType> {
    UnkTutorialList_le1a27c() : CRntVector<EMapTutoType>(0xf) {}
    ~UnkTutorialList_le1a27c() { Free(); }

    bool Has(EMapTutoType tutorial) const {
        for (u32 i = 0; i < count; ++i)
            if (data[i] == tutorial)
                return true;
        return false;
    }
};

// The blackboard name of an actor's property, built in place.
struct UnkActorPropertyName_le1a27c {
    alignas(8) u8 storage[sizeof(base::reflection::PropertyBlackboardIds::Value)];

    UnkActorPropertyName_le1a27c(u8* property, const CStrId& actor) {
        fn_71004f1748(reinterpret_cast<base::reflection::PropertyBlackboardIds::Value*>(storage),
                      reinterpret_cast<base::reflection::UnkReflRegistryItem*>(property), actor);
    }
    ~UnkActorPropertyName_le1a27c() { Id().~CStrId(); }

    CStrId& Id() { return *reinterpret_cast<CStrId*>(storage); }
};

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

static inline void GetBool(CBlackboard* blackboard, const CStrId& section, const CStrId& name, bool* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &name, out);
}

static inline void GetFloat(CBlackboard* blackboard, const CStrId& section, const CStrId& name, f32* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395b34(s, &name, out);
}

// Reads the value `name` names in the blackboard section `section` into `out`; false when the section, the
// property or its value is missing.
template <class Tag>
static inline bool ReadValue_le1a27c(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                                     void* out) {
    CBlackboard::CSection* s = fn_7101047270(blackboard, section);
    return s && base::refl_GetKeyedValue<Tag>(reinterpret_cast<char*>(s),
                                              reinterpret_cast<const base::UnkStrIdMember*>(&name.id), out);
}

// Whether the cutscene `path` names has been seen.
static inline bool SeenCutscene(void* manager, CFilePathStrId path) {
    return fn_71011986e0(manager, &path) != 0;
}

template <class T, const CClass* (*GetClass)()>
static inline T* As_le1a27c(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), GetClass()) ? static_cast<T*>(object) : nullptr;
}

// The team manager, created on first use.
static inline UnkTeamManager_le1a27c* TeamManager_le1a27c() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return reinterpret_cast<UnkTeamManager_le1a27c*>(manager);
}

TTooltipConditions fn_7100e1a27c() {
    CBlackboard* blackboard = &reinterpret_cast<UnkGameManagerBoard_le1a27c*>(g_unk_7101d47310)->blackboard;
    TTooltipConditions conditions;
    static const CStrId s_inventory("PLAYER_INVENTORY", true);
    for (u32 i = 0; i < static_cast<u32>(ETooltipCond::Count); ++i) {
        switch (static_cast<ETooltipCond>(i)) {
        case ETooltipCond::Bomb: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275a4d8).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::Bomb);
            break;
        }
        case ETooltipCond::CentralUnit: {
            UnkCentralUnitList* units = fn_7100772c98();
            for (UnkCentralUnitEntry **it = units->data, **end = it + units->count; it != end; ++it) {
                if (!*it)
                    continue;
                auto* component = reinterpret_cast<UnkCentralUnitComponent_le1a27c*>((*it)->object);
                if (component && component->state && (component->state->kind == 3 || component->state->kind == 4)) {
                    conditions.Set(ETooltipCond::CentralUnit);
                    break;
                }
            }
            break;
        }
        case ETooltipCond::ChargeBeam: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275a518).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::ChargeBeam);
            break;
        }
        case ETooltipCond::ChozoWarrior: {
            UnkWarriorXAI_le1a27c* warrior_x = nullptr;
            UnkWarriorAI_le1a27c* warrior = nullptr;
            if (UnkBossHolder_le1a27c* boss = TeamManager_le1a27c()->boss) {
                if (UnkBossActor_le1a27c* actor = boss->actor) {
                    warrior = As_le1a27c<UnkWarriorAI_le1a27c, fn_7100497f2c>(actor->ai);
                    warrior_x = As_le1a27c<UnkWarriorXAI_le1a27c, fn_710048db44>(actor->ai);
                }
            }
            if (warrior || warrior_x)
                conditions.Set(ETooltipCond::ChozoWarrior);
            break;
        }
        case ETooltipCond::DiscoveredEmmyZone: {
            static const CFilePathStrId s_enter_zone("cutscenes/0036enteremmyzone/0036enteremmyzone.bmscu", true);
            if (SeenCutscene(g_unk_7101d47330, s_enter_zone))
                conditions.Set(ETooltipCond::DiscoveredEmmyZone);
            break;
        }
        case ETooltipCond::DiscoveredEmmyDoors: {
            static const CStrId s_scenario("s010_cave", true);
            static const CStrId s_access_point("PRP_CV_AccessPoint002", true);
            bool used = false;
            GetBool(blackboard, s_scenario, UnkActorPropertyName_le1a27c(g_unk_7172753148, s_access_point).Id(), &used);
            if (used)
                conditions.Set(ETooltipCond::DiscoveredEmmyDoors);
            break;
        }
        case ETooltipCond::DiscoveredEmmyCave: {
            static const CFilePathStrId s_cave_appears(
                "cutscenes/0037emmycaveappears/0037emmycaveappears.bmscu", true);
            if (SeenCutscene(g_unk_7101d47330, s_cave_appears))
                conditions.Set(ETooltipCond::DiscoveredEmmyCave);
            break;
        }
        case ETooltipCond::GhostDash: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275aad8).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::GhostDash);
            break;
        }
        case ETooltipCond::HiddenItemTutorial: {
            CStrId minimap("MINIMAP", true);
            UnkTutorialList_le1a27c tutorials;
            ReadValue_le1a27c<UnkTutorialsTag_le1a27c>(blackboard, minimap, Qid(g_unk_71727ca250), &tutorials);
            if (tutorials.Has(EMapTutoType::HINT_ZONE))
                conditions.Set(ETooltipCond::HiddenItemTutorial);
            break;
        }
        case ETooltipCond::IceMissile: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275a798).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::IceMissile);
            break;
        }
        case ETooltipCond::LineBomb: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275a7d8).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::LineBomb);
            break;
        }
        case ETooltipCond::Magnet: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275a9d8).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::Magnet);
            break;
        }
        case ETooltipCond::MapRoomUsed: {
            auto* scenarios = reinterpret_cast<const CRntVector<CStrId>*>(fn_7100e68844());
            for (const CStrId& scenario : *scenarios) {
                bool acquired = false;
                GetBool(blackboard, scenario, Qid(g_unk_7172750dd0).id, &acquired);
                if (acquired) {
                    conditions.Set(ETooltipCond::MapRoomUsed);
                    break;
                }
            }
            break;
        }
        case ETooltipCond::MorphBall: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275a8d8).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::MorphBall);
            break;
        }
        case ETooltipCond::OpticCamouflage: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275aa58).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::OpticCamouflage);
            break;
        }
        case ETooltipCond::SpaceJump: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275a958).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::SpaceJump);
            break;
        }
        case ETooltipCond::SpeedBooster: {
            f32 amount = 0.0f;
            GetFloat(blackboard, s_inventory, Qid(g_unk_717275aa98).id, &amount);
            if (amount > 0.0f)
                conditions.Set(ETooltipCond::SpeedBooster);
            break;
        }
        case ETooltipCond::TeleportUsed: {
            bool used = false;
            GetBool(blackboard, GameManagerIdTable().field_0x1150, Qid(g_unk_7172759438).id, &used);
            if (used)
                conditions.Set(ETooltipCond::TeleportUsed);
            break;
        }
        case ETooltipCond::TeleportWorldUnlocked: {
            bool unlocked = false;
            GetBool(blackboard, GameManagerIdTable().field_0x1150, Qid(g_unk_7172759478).id, &unlocked);
            if (unlocked)
                conditions.Set(ETooltipCond::TeleportWorldUnlocked);
            break;
        }
        case ETooltipCond::XParasite: {
            bool released = false;
            GetBool(blackboard, GameManagerIdTable().field_0x1150, Qid(g_unk_7172759178).id, &released);
            if (released)
                conditions.Set(ETooltipCond::XParasite);
            break;
        }
        default:
            break;
        }
    }
    return conditions;
}
