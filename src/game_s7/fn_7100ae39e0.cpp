// Static initialiser of a reflected unit: the header ids, then the unit's own statics and
// registrations (helpers in UnkStaticInitS7.h). Layouts are placeholders.
#include "game/GUI/CMissionLog.h"
#include "UnkStaticInitS7.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CHeatRoomComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"

using namespace unk_static_init;

struct UnkStatics_7100ae39e0 {
    HeaderIds ids;
};
extern UnkStatics_7100ae39e0 g_unk_717275b550 __attribute__((visibility("hidden")));
extern UnkPropertyEx<> g_unk_7172758b70;
extern UnkPropertyEx<> g_unk_7172758bf0;
extern UnkPropertyEx<> g_unk_7172758c70;
extern UnkPropertyEx<0x160> g_unk_7172758e30;
extern UnkPropertyEx<> g_unk_7172758fb8;
extern UnkPropertyEx<> g_unk_7172758ff8;
extern UnkPropertyEx<> g_unk_7172759038;
extern UnkPropertyEx<> g_unk_7172759078;
extern UnkPropertyEx<> g_unk_71727590b8;
extern UnkPropertyEx<> g_unk_71727591f8;
extern UnkPropertyEx<> g_unk_71727592b8;
extern UnkPropertyEx<> g_unk_71727592f8;
extern UnkPropertyEx<> g_unk_7172759338;
extern UnkPropertyEx<> g_unk_7172759378;
extern UnkPropertyEx<> g_unk_71727593b8;
extern UnkPropertyEx<0x160> g_unk_71727594f8;
extern UnkPropertyEx<0x160> g_unk_7172759680;
extern UnkPropertyEx<0x160> g_unk_7172759848;
extern UnkPropertyEx<0x160> g_unk_7172759e10;
extern UnkPropertyEx<> g_unk_7172759f98;
extern UnkPropertyEx<> g_unk_717275abd8;
extern UnkPropertyEx<> g_unk_717275ac98;
extern StrIdBase g_unk_717275acd8;
extern void* g_unk_7101a97630[];
void fn_7100ae25d0(void* p);
void fn_7100ae04dc(void* p);
extern StrIdBase g_unk_717275ad60;
extern void* g_unk_7101a97688[];
void fn_7100ae272c(void* p);
void fn_7100ae05a8(void* p);
extern StrIdBase g_unk_717275ada8;
extern void* g_unk_7101a976e0[];
void fn_7100ae2888(void* p);
void fn_7100ae0674(void* p);
extern UnkEnumType g_unk_7101d60e78;
extern StrIdBase g_unk_717275ae70;
extern void* g_unk_7101a97738[];
void fn_7100ae29e4(void* p);
void fn_7100ae0740(void* p);
extern StrIdBase g_unk_717275af38;
extern void* g_unk_7101a97790[];
void fn_7100ae2b40(void* p);
void fn_7100ae080c(void* p);
extern StrIdBase g_unk_717275b0c0;
extern void* g_unk_7101a977e8[];
void fn_7100ae2c9c(void* p);
void fn_7100ae08d8(void* p);
extern StrIdBase g_unk_717275b388;

// NON_MATCHING(minor): register allocation only: from the first property on, the original keeps the id
// constructor's flag (1) in w24 across calls where ours rematerialises it (5 more movs in
// the original); the instructions are otherwise the same.
void fn_7100ae39e0() {
    InitHeaderIds(&g_unk_717275b550.ids);
    InitPropertyEx(&g_unk_7172758b70, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "Version", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758bb0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ModifiedBuildVersionNumber", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758bf0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "CreatedBuildVersionNumber", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758c30, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "UserID", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758c70, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "HUD", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758cb0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "Description", TypeOf<base::reflection::ValueType<base::global::CRntString>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758cf0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "TotalPlayTime", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758d30, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "TotalCummulativePlayTime", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758d70, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "RawPlayTime", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758db0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "Completion", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758df0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "I_AM_A_CHEATER", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758e30, g_unk_7101a889c8, g_unk_71726db788, g_unk_7101a8d830, fn_7100ae9cc8, "aLevelProgress", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_7100a24a50);
    InitPropertyEx(&g_unk_7172758fb8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ProgressStat_PlayerDeaths", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172758ff8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ProgressStat_DamageReceived", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759038, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ProgressStat_BossesKilled", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759078, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ProgressStat_ShotKills", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727590b8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ProgressStat_PlayerSaves", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727590f8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "NumTanksPickedUp", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759138, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "NumTanksPickedUpMax", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759178, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "QUARENTINE_OPENED", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727591b8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "PROFESSOR_MET", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727591f8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "PRECOOLDOWN", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759238, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "COOLDOWN", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759278, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "COOLDOWNFINISHED", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727592b8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "XPARASITE", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727592f8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ADAMDIALOGUE", TypeOf<base::reflection::ValueType<base::global::CStrId>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759338, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "SHOWADAMDIALOGUE", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759378, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ShowSamusShip", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727593b8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ShowRemainingEmmis", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727593f8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "NumEmmisDefeated", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759438, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "TeleportUsed", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759478, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "TeleportWorldUnlocked", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727594b8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "SaveDataID", TypeOf<base::reflection::ValueType<base::global::CRntString>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_71727594f8, g_unk_7101a889c8, g_unk_71726db788, g_unk_7101a8d830, fn_7100ae9cc8, "ExecutedCoolShinesparks", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_7100a24a50);
    InitPropertyEx(&g_unk_7172759680, g_unk_7101a889c8, g_unk_71726db788, g_unk_7101a8d830, fn_7100ae9cc8, "aDefeatedBosses", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_7100a24a50);
    InitPropertyEx(&g_unk_7172759808, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ScenarioActiveCollider", TypeOf<base::reflection::ValueType<base::global::CStrId>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759848, g_unk_7101a889c8, g_unk_71726db788, g_unk_7101a8d830, fn_7100ae9cc8, "aBossDiscovered", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_7100a24a50);
    InitPropertyEx(&g_unk_71727599d0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "LevelID", TypeOf<base::reflection::ValueType<base::global::CRntString>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759a10, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ScenarioID", TypeOf<base::reflection::ValueType<base::global::CRntString>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759a50, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "StartPoint", TypeOf<base::reflection::ValueType<base::global::CRntString>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759a90, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "CheckPointKey", TypeOf<base::reflection::ValueType<base::global::CRntString>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759ad0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "GameCompleted", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759b10, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "Volume", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759b50, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "Subtitles", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759b90, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "Vibration", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759bd0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "Brightness", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759c10, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "CreditsButtonSeen", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759c50, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "HardModeButtonSeen", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759c90, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "FusionModeButtonSeen", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759cd0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "AmiiboButtonSeen", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759d10, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "MenuAmiiboTutorialPlayed", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759d50, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "FusionMode", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759d90, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "Difficulty", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759dd0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "SuitsUnlocked", TypeOf<base::reflection::ValueType<u32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759e10, g_unk_7101a889c8, g_unk_71726db788, g_unk_7101a8d830, fn_7100ae9cc8, "aChozoPartsSeen", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_7100a24a50);
    InitPropertyEx(&g_unk_7172759f98, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_NONE", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_7172759fd8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_METROID_COUNT", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a018, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_METROID_TOTAL_COUNT", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a058, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_MAX_LIFE", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a098, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_LIFE_SHARDS", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a0d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_TOTAL_LIFE_SHARDS", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a118, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_CURRENT_LIFE", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a158, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_MAX_SPECIAL_ENERGY", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a198, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_CURRENT_SPECIAL_ENERGY", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a1d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_MISSILE_CURRENT", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a218, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_MISSILE_MAX", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a258, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_POWER_BOMB_CURRENT", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a298, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_POWER_BOMB_MAX", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a2d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_ENERGY_TANK_SHARDS", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a318, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_ENERGY_TANKS", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a358, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_MISSILE_TANKS", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a398, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_MISSILE_PLUS_TANKS", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a3d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_POWER_BOMB_TANKS", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a418, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_HYPER_SUIT", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a458, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_GRAVITY_SUIT", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a498, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_VARIA_SUIT", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a4d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_BOMB", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a518, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_CHARGE_BEAM", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a558, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_DIFFUSION_BEAM", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a598, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_GRAPPLE_BEAM", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a5d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_WIDE_BEAM", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a618, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_ICE_BEAM", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a658, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_WAVE_BEAM", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a698, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_SPAZER_BEAM", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a6d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_PLASMA_BEAM", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a718, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_HYPER_BEAM", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a758, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_SUPER_MISSILE", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a798, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_ICE_MISSILE", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a7d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_LINE_BOMB", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a818, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_WEAPON_POWER_BOMB", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a858, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_SPECIAL_ENERGY", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a898, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_DOUBLE_JUMP", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a8d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_MORPH_BALL", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a918, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_SCREW_ATTACK", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a958, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_SPACE_JUMP", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a998, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_SPRING_BALL", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275a9d8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_MAGNET_GLOVE", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275aa18, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_FLOOR_SLIDE", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275aa58, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_OPTIC_CAMOUFLAGE", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275aa98, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_SPEED_BOOSTER", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275aad8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_GHOST_AURA", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275ab18, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_METROIDNIZATION", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275ab58, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_SONAR", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275ab98, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_MULTILOCKON", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275abd8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_SPECIAL_ENERGY_SCANNING_PULSE", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275ac18, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_CENTRAL_UNIT_ENERGY", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275ac58, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "ITEM_CENTRAL_UNIT_DECAYED_ENERGY", TypeOf<base::reflection::ValueType<f32>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitPropertyEx(&g_unk_717275ac98, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "CUTSCENE_THEATRE_CUTSCENE", TypeOf<base::reflection::ValueType<base::global::CRntString>>(), fn_71004fd2cc, fn_71004fa3b8);
    InitId(&g_unk_717275acd8, "MISSION_LOG");
    InitPropertyEx(&g_unk_717275ace0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97630, fn_71002ef5bc, "EventsList", &g_unk_7172764a30, fn_7100ae25d0, fn_7100ae04dc);
    InitPropertyEx(&g_unk_717275ad20, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97630, fn_71002ef5bc, "TutosList", &g_unk_7172764a30, fn_7100ae25d0, fn_7100ae04dc);
    InitId(&g_unk_717275ad60, "CHOZO_GALLERY");
    InitPropertyEx(&g_unk_717275ad68, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97688, fn_71002ef5bc, "ShowNewItemPopUp", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae272c, fn_7100ae05a8);
    InitId(&g_unk_717275ada8, "CHOZO_ARCHIVES");
    InitPropertyEx(&g_unk_717275adb0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a976e0, fn_71002ef5bc, "UnlockedArchives", &g_unk_7101d5c998, fn_7100ae2888, fn_7100ae0674);
    InitPropertyEx(&g_unk_717275adf0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a976e0, fn_71002ef5bc, "ArchivesLocked", &g_unk_7101d60e78, fn_7100ae2888, fn_7100ae0674);
    InitPropertyEx(&g_unk_717275ae30, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a976e0, fn_71002ef5bc, "SecretVisited", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2888, fn_7100ae0674);
    InitId(&g_unk_717275ae70, "ENDING_REWARDS");
    InitPropertyEx(&g_unk_717275ae78, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97738, fn_71002ef5bc, "UnlockedRewards", &g_unk_7101d5c998, fn_7100ae29e4, fn_7100ae0740);
    InitPropertyEx(&g_unk_717275aeb8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97738, fn_71002ef5bc, "RewardsLocked", &g_unk_7101d60e78, fn_7100ae29e4, fn_7100ae0740);
    InitPropertyEx(&g_unk_717275aef8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97738, fn_71002ef5bc, "SecretVisited", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae29e4, fn_7100ae0740);
    InitId(&g_unk_717275af38, "GALLERY");
    InitPropertyEx(&g_unk_717275af40, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97790, fn_71002ef5bc, "MetroidIIUnlocked", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2b40, fn_7100ae080c);
    InitPropertyEx(&g_unk_717275af80, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97790, fn_71002ef5bc, "ConceptArtUnlocked", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2b40, fn_7100ae080c);
    InitPropertyEx(&g_unk_717275afc0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97790, fn_71002ef5bc, "MusicUnlocked", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2b40, fn_7100ae080c);
    InitPropertyEx(&g_unk_717275b000, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97790, fn_71002ef5bc, "MetroidIISeen", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2b40, fn_7100ae080c);
    InitPropertyEx(&g_unk_717275b040, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97790, fn_71002ef5bc, "ConceptArtSeen", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2b40, fn_7100ae080c);
    InitPropertyEx(&g_unk_717275b080, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a97790, fn_71002ef5bc, "MusicSeen", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2b40, fn_7100ae080c);
    InitId(&g_unk_717275b0c0, "AMIIBO_LOGIC");
    InitPropertyEx(&g_unk_717275b0c8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "FirstTimeAmiibo", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b108, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "CazadoraSamusUsed", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b148, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "CazadoraEmmyUsed", TypeOf<base::reflection::ValueType<bool>>(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b188, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "CazadoraSamusLastTimeSnapShot", fn_710000ffd0(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b1c8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "CazadoraEmmyLastTimeSnapShot", fn_710000ffd0(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b208, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "SmashBrosSamusLastTimeSnapShot", fn_710000ffd0(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b248, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "SmashBrosDarkSamusLastTimeSnapShot", fn_710000ffd0(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b288, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "SmashBrosZeroSamusLastTimeSnapShot", fn_710000ffd0(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b2c8, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "SmashBrosRidleyLastTimeSnapShot", fn_710000ffd0(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b308, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "SamusReturnsSamusLastTimeSnapShot", fn_710000ffd0(), fn_7100ae2c9c, fn_7100ae08d8);
    InitPropertyEx(&g_unk_717275b348, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a977e8, fn_71002ef5bc, "SamusReturnsMetroidLastTimeSnapShot", fn_710000ffd0(), fn_7100ae2c9c, fn_7100ae08d8);
    InitId(&g_unk_717275b388, "LUA");
}
