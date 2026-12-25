// CPlayerLifeComponent's unit (tools/tu_map.py unit 2716): scales a damage request before the player takes it, by
// the game mode (in easy mode by the boss being fought), then by the gravity or varia suit. Returns how the
// suit took it: 6 when it stops that kind of damage, else 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CInventoryComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkPlayerLifeTunable.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU695.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkBossAIComponent;

// Which boss (or boss variant) `self` is in the area `id`, -1 for none.
s64 fn_71003af37c(UnkBossAIComponent* self, CStrId id, bool flag);

// What fn_7100dffc58 returns.
enum UnkGameMode_l166c6c : s32 {
    kModeHard = 1,
    kModeDread = 2,
    kModeEasy = 3,
};

// An actor's AI component.
struct UnkActorAI_l166c6c : ReflectedObject {};

struct UnkBossActor_l166c6c {
    u8 pad_0x0[0x240];
    UnkActorAI_l166c6c* ai;  // 0x240
};

struct UnkTeamTarget_l166c6c {
    u8 pad_0x0[0x10];
    UnkBossActor_l166c6c* actor;  // 0x10
};

struct UnkTeamManager_l166c6c {
    u8 pad_0x0[0x100];
    UnkTeamTarget_l166c6c* target;  // 0x100
};

struct UnkLifeOwner_l166c6c {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
};

struct UnkPlayerLife_l166c6c {
    u8 pad_0x0[0x30];
    UnkLifeOwner_l166c6c* owner;  // 0x30
    u8 pad_0x38[0x50 - 0x38];
    f32 max_life;  // 0x50
};

struct UnkDamageRequest_l166c6c {
    u8 pad_0x0[0xb6];
    u16 flags;  // 0xb6
    CStrId id;  // 0xb8
    u8 pad_0xc0[0xd5 - 0xc0];
    bool suit_reduces;  // 0xd5
    u8 pad_0xd6[0xf8 - 0xd6];
    f32 damage;  // 0xf8
};
static_assert(__builtin_offsetof(UnkDamageRequest_l166c6c, damage) == 0xf8, "layout");

static inline UnkTeamManager_l166c6c* TeamManager() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return reinterpret_cast<UnkTeamManager_l166c6c*>(manager);
}

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return m;
}

// The actor's AI when it is a CBossAIComponent.
static inline UnkActorAI_l166c6c* AsBossAI(UnkActorAI_l166c6c* ai) {
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003ab524()) ? ai : nullptr;
}

static inline UnkActorAI_l166c6c* AsCoreXAI(UnkActorAI_l166c6c* ai) {
    return fn_710009d50c(ai->refl_GetDynamicClass(), fn_71004d94cc()) ? ai : nullptr;
}

// The AI of the boss being fought: the team's target, else the first one registered.
static inline UnkActorAI_l166c6c* CurrentBoss() {
    UnkActorAI_l166c6c* boss = nullptr;
    UnkTeamTarget_l166c6c* target = TeamManager()->target;
    if (target && target->actor)
        boss = AsBossAI(target->actor->ai);
    if (!boss)
        boss = static_cast<UnkActorAI_l166c6c*>(
            fn_7100475564(reinterpret_cast<UnkNodeSet695_b43a1*>(reinterpret_cast<char*>(Manager()) + 0x228)));
    return boss;
}

static inline void SetDamage(UnkDamageRequest_l166c6c* request, f32 damage) {
    fn_71008c1538(reinterpret_cast<UnkRequest*>(request), damage);
}

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

u32 fn_7101166c6c(UnkGrabLife_A2_b71* life, UnkGrabRequest_A2_b71* damage_request) {
    auto* self = reinterpret_cast<UnkPlayerLife_l166c6c*>(life);
    auto* request = reinterpret_cast<UnkDamageRequest_l166c6c*>(damage_request);
    const UnkPlayerLifeTunable& tunable = g_tunable_player_life_component;

    f32 mult = 1.0f;
    switch (fn_7100dffc58(g_unk_7101d47310)) {
    case kModeEasy:
        mult = tunable.fEasyModeDamageMult;
        break;
    case kModeDread:
        mult = tunable.fHardModeDamageMult;
        break;
    case kModeHard:
        mult = tunable.fHardModeDamageMult;
        break;
    }

    if (fn_7100dffc58(g_unk_7101d47310) == kModeEasy) {
        if (UnkActorAI_l166c6c* boss = CurrentBoss()) {
            const CStrId& area = *fn_7100de9bf8(g_unk_7101d47310);
            switch (fn_71003af37c(reinterpret_cast<UnkBossAIComponent*>(boss), area, true)) {
            case -1: {
                if (AsCoreXAI(boss)) {
                    static const CStrId s_escue_area("s070_basesanc", true);
                    if (area == s_escue_area)
                        mult = tunable.fEasyModeDamageMult_Escue;
                    else
                        mult = tunable.fEasyModeDamageMult_Golzuna;
                }
                break;
            }
            case 0:
                mult = tunable.fEasyModeDamageMult_Corpius;
                break;
            case 1:
                mult = tunable.fEasyModeDamageMult_Kraid;
                break;
            case 2:
                mult = tunable.fEasyModeDamageMult_Drogyga;
                break;
            case 3:
                mult = tunable.fEasyModeDamageMult_Experiment57;
                break;
            case 4:
                mult = tunable.fEasyModeDamageMult_RavenBeak;
                break;
            case 5:
                mult = tunable.fEasyModeDamageMult_EliteChozoSoldier;
                break;
            case 6:
                mult = tunable.fEasyModeDamageMult_ChozoSoldierGhavoran;
                break;
            case 7:
                mult = tunable.fEasyModeDamageMult_ChozoSoldierElun;
                break;
            case 8:
                mult = tunable.fEasyModeDamageMult_ChozoSoldierArtaria;
                break;
            case 9:
                mult = tunable.fEasyModeDamageMult_ChozoSoldierHanubia;
                break;
            case 10:
                mult = tunable.fEasyModeDamageMult_ChozoRobotGhavoran;
                break;
            case 11:
                mult = tunable.fEasyModeDamageMult_ChozoRobotFerenia;
                break;
            case 12:
                mult = tunable.fEasyModeDamageMult_ChozoRobotx2Ferenia;
                break;
            case 13:
                mult = tunable.fEasyModeDamageMult_ChozoRobotx2Burenia;
                break;
            case 14:
                mult = tunable.fEasyModeDamageMult_Escue;
                break;
            case 15:
                mult = tunable.fEasyModeDamageMult_Golzuna;
                break;
            }
        }
    }

    if (mult != 1.0f && !(request->flags & 0x112)) {
        bool deadly = false;
        if (fn_7100dffc58(g_unk_7101d47310) == kModeDread) {
            static const CStrId s_emmy_wave("emmywave", true);
            if (request->damage > 0.0f || request->id == s_emmy_wave) {
                static const CStrId s_kraid_belly("fDamageKraidInsideBelly", true);
                deadly = !(request->id == s_kraid_belly);
            }
        }
        SetDamage(request, deadly ? self->max_life + self->max_life : mult * request->damage);
    }

    u32 result = 0;
    if (UnkInventory* inventory = self->owner->inventory) {
        if (fn_71011428bc(inventory, ItemId(g_unk_717275a458))) {  // ITEM_GRAVITY_SUIT
            result = request->flags & 0x12 ? 6 : 0;
            if (request->suit_reduces)
                SetDamage(request, request->damage * tunable.fGravitySuitDamageMult);
        } else if (fn_71011428bc(inventory, ItemId(g_unk_717275a498))) {  // ITEM_VARIA_SUIT
            result = request->flags & 0x2 ? 6 : 0;
            if (request->suit_reduces)
                SetDamage(request, request->damage * tunable.fVariaSuitDamageMult);
        }
    }
    return result;
}
