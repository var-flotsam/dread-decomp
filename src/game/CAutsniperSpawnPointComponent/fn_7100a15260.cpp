// Copies of fn_7100d2ac00 (src/base/reflection/fn_7100b04900.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_7100a15260, fn_7100a1d550, fn_7100a419e0, fn_7100a4d830, fn_7100a51650, fn_7100ac1950, fn_7100967ec0, fn_71009bbed0.
// Per-TU static initialisers (unguarded; destructors registered with fn_7100000250, the
// __cxa_atexit stub). Each TU first builds the same header data (a word and the "binaries" and
// "sources" ids), then registers its reflected types: a class or enum type built from its name
// (destroyed at exit) and noted in the TU's registry flags, and for enums a pair of converter
// records (to and from the integer type) registered with fn_71000a16c4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLoadingScreenData.h"
#include "base/reflection.h"
#include "base/reflection/CEnumType.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassAnalogAimTrack.h"
#include "game/CCharClassCommanderWingsTrack.h"
#include "game/CCharClassSetCameraNearEvent.h"
#include "game/CCharClassToStateTrack.h"
#include "game/CExplosionGfx.h"
#include "game/CharClassSakaiModifyShieldEvent.h"
#include "game/IPath.h"
#include "game/UnkTU1640.h"
#include "game/UnkTU1726.h"
#include "game/UnkTU2176.h"
#include "game/UnkTU2180.h"
#include "game/UnkTU2201.h"
#include "game/UnkTU2203.h"
#include "game/UnkTU2526.h"
#include "game/UnkTU2528.h"
#include "game/UnkTU2536.h"
#include "game/UnkTU2555.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU2559.h"
#include "game/UnkTUInit.h"
#include "base/reflection/TypeObject.h"

extern UnkTUHeader g_unk_71727553d0 __attribute__((visibility("hidden")));
extern UnkTUHeader g_unk_717274c100 __attribute__((visibility("hidden")));
extern UnkTUHeader g_unk_717274b5e0 __attribute__((visibility("hidden")));
extern UnkTUHeader g_unk_717274a1f8 __attribute__((visibility("hidden")));
extern UnkTUHeader g_unk_71727454b0 __attribute__((visibility("hidden")));
extern UnkTUHeader g_unk_71727446e0 __attribute__((visibility("hidden")));
extern UnkTUHeader g_unk_717273db38 __attribute__((visibility("hidden")));
extern UnkTUHeader g_unk_717273a448 __attribute__((visibility("hidden")));
namespace CCharClassProjectileMovement { enum class EProjectileMeleeHitReaction : s32; }
template <> UnkReflType base::reflection::TypeObject<CCharClassProjectileMovement::EProjectileMeleeHitReaction, UnkReflType>::object asm("g_type_CCharClassProjectileMovement_EProjectileMeleeHitReaction");
namespace CPerceptionModifierLogicAction { enum class EMode : s32; }
template <> UnkReflType base::reflection::TypeObject<CPerceptionModifierLogicAction::EMode, UnkReflType>::object asm("g_type_CPerceptionModifierLogicAction_EMode");
namespace CEmmyStateOverrideLogicAction { enum class EMode : s32; }
template <> UnkReflType base::reflection::TypeObject<CEmmyStateOverrideLogicAction::EMode, UnkReflType>::object asm("g_type_CEmmyStateOverrideLogicAction_EMode");
namespace CSaveGameLogicAction { enum class EDestination : s32; }
template <> UnkReflType base::reflection::TypeObject<CSaveGameLogicAction::EDestination, UnkReflType>::object asm("g_type_CSaveGameLogicAction_EDestination");
enum class ESlidleOutSpawnPointDir : s32;
template <> UnkReflType base::reflection::TypeObject<ESlidleOutSpawnPointDir, UnkReflType>::object asm("g_type_ESlidleOutSpawnPointDir");
enum class EAutsniperSpawnPointDir : s32;
template <> UnkReflType base::reflection::TypeObject<EAutsniperSpawnPointDir, UnkReflType>::object asm("g_type_EAutsniperSpawnPointDir");
enum class ENavMeshItemType : s32;
template <> UnkReflType base::reflection::TypeObject<ENavMeshItemType, UnkReflType>::object asm("g_type_ENavMeshItemType");
namespace CCharClassEnemyMovement { enum class ETurn180Mode : s32; }
template <> UnkReflType base::reflection::TypeObject<CCharClassEnemyMovement::ETurn180Mode, UnkReflType>::object asm("g_type_CCharClassEnemyMovement_ETurn180Mode");
void fn_7100ac0400();
void fn_7100a508e0();
void fn_7100a4cec8();
void fn_7100a40bd0();
void fn_7100a1cb90();
void fn_7100a14aac();
void fn_71009bb360();
void fn_7100955f6c();
extern char g_unk_7172755380;
extern char g_unk_717274c0b0;
extern char g_unk_717274b590;
extern char g_unk_717274a1a8;
extern char g_unk_7172745460;
extern char g_unk_7172744690;
extern char g_unk_717273dae8;
extern char g_unk_717273a3f8;
void fn_7100ac1844(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a514f8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a4d72c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a41910(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a1d440(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a15168(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71009bbdc0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710096501c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100ac1850(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a51504(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a4d738(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a4191c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a1d44c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a15174(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71009bbdcc(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100965028(void* dst, const void* src) __attribute__((visibility("hidden")));
extern base::reflection::TypeConverter g_unk_7172755388;
extern base::reflection::TypeConverter g_unk_717274c0b8;
extern base::reflection::TypeConverter g_unk_717274b598;
extern base::reflection::TypeConverter g_unk_717274a1b0;
extern base::reflection::TypeConverter g_unk_7172745468;
extern base::reflection::TypeConverter g_unk_7172744698;
extern base::reflection::TypeConverter g_unk_717273daf0;
extern base::reflection::TypeConverter g_unk_717273a400;
extern base::reflection::TypeConverter g_unk_71727553a8;
extern base::reflection::TypeConverter g_unk_717274c0d8;
extern base::reflection::TypeConverter g_unk_717274b5b8;
extern base::reflection::TypeConverter g_unk_717274a1d0;
extern base::reflection::TypeConverter g_unk_7172745488;
extern base::reflection::TypeConverter g_unk_71727446b8;
extern base::reflection::TypeConverter g_unk_717273db10;
extern base::reflection::TypeConverter g_unk_717273a420;
extern char g_unk_71727553c8;
extern char g_unk_717274c0f8;
extern char g_unk_717274b5d8;
extern char g_unk_717274a1f0;
extern char g_unk_71727454a8;
extern char g_unk_71727446d8;
extern char g_unk_717273db30;
extern char g_unk_717273a440;
extern UnkReflType g_unk_71727553f0 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_717274c120 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_717274b600 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_717274a218 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_71727454d0 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_7172744700 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_717273db58 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_717273a468 __attribute__((visibility("hidden")));

void fn_7100a14bf8(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100a1cd3c(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100a40d1c(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100a4d014(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100a50a2c(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100ac05ac(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100956118(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_71009bb50c(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void CAutsniperSpawnPointComponent_InitStatics() {
    InitHeader(g_unk_71727446e0);
    InitEnum(&base::reflection::TypeObject<EAutsniperSpawnPointDir, UnkReflType>::object, "EAutsniperSpawnPointDir", fn_7100a14bf8, fn_7100a14aac);
    fn_710009ec00(&g_unk_7172744690, &base::reflection::TypeObject<EAutsniperSpawnPointDir, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<EAutsniperSpawnPointDir, UnkReflType>::object, g_unk_7172744698, fn_7100a15168, g_unk_71727446b8, fn_7100a15174);
    fn_7100a14d7c();
    fn_710009ec00(&g_unk_71727446d8, &g_unk_7172744700);
}

void CSlidleSpawnPointComponent_InitStatics() {
    InitHeader(g_unk_71727454b0);
    InitEnum(&base::reflection::TypeObject<ESlidleOutSpawnPointDir, UnkReflType>::object, "ESlidleOutSpawnPointDir", fn_7100a1cd3c, fn_7100a1cb90);
    fn_710009ec00(&g_unk_7172745460, &base::reflection::TypeObject<ESlidleOutSpawnPointDir, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<ESlidleOutSpawnPointDir, UnkReflType>::object, g_unk_7172745468, fn_7100a1d440, g_unk_7172745488, fn_7100a1d44c);
    fn_7100a1cec0();
    fn_710009ec00(&g_unk_71727454a8, &g_unk_71727454d0);
}

void CSaveGameLogicAction_InitStatics() {
    InitHeader(g_unk_717274a1f8);
    InitEnum(&base::reflection::TypeObject<CSaveGameLogicAction::EDestination, UnkReflType>::object, "CSaveGameLogicAction::EDestination", fn_7100a40d1c, fn_7100a40bd0);
    fn_710009ec00(&g_unk_717274a1a8, &base::reflection::TypeObject<CSaveGameLogicAction::EDestination, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<CSaveGameLogicAction::EDestination, UnkReflType>::object, g_unk_717274a1b0, fn_7100a41910, g_unk_717274a1d0, fn_7100a4191c);
    fn_7100a40ea0();
    fn_710009ec00(&g_unk_717274a1f0, &g_unk_717274a218);
}

void CEmmyStateOverrideLogicAction_InitStatics() {
    InitHeader(g_unk_717274b5e0);
    InitEnum(&base::reflection::TypeObject<CEmmyStateOverrideLogicAction::EMode, UnkReflType>::object, "CEmmyStateOverrideLogicAction::EMode", fn_7100a4d014, fn_7100a4cec8);
    fn_710009ec00(&g_unk_717274b590, &base::reflection::TypeObject<CEmmyStateOverrideLogicAction::EMode, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<CEmmyStateOverrideLogicAction::EMode, UnkReflType>::object, g_unk_717274b598, fn_7100a4d72c, g_unk_717274b5b8, fn_7100a4d738);
    fn_7100a4d198();
    fn_710009ec00(&g_unk_717274b5d8, &g_unk_717274b600);
}

void CPerceptionModifierLogicAction_InitStatics() {
    InitHeader(g_unk_717274c100);
    InitEnum(&base::reflection::TypeObject<CPerceptionModifierLogicAction::EMode, UnkReflType>::object, "CPerceptionModifierLogicAction::EMode", fn_7100a50a2c, fn_7100a508e0);
    fn_710009ec00(&g_unk_717274c0b0, &base::reflection::TypeObject<CPerceptionModifierLogicAction::EMode, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<CPerceptionModifierLogicAction::EMode, UnkReflType>::object, g_unk_717274c0b8, fn_7100a514f8, g_unk_717274c0d8, fn_7100a51504);
    fn_7100a50bb0();
    fn_710009ec00(&g_unk_717274c0f8, &g_unk_717274c120);
}

void CCharClassProjectileMovement_InitStatics() {
    InitHeader(g_unk_71727553d0);
    InitEnum(&base::reflection::TypeObject<CCharClassProjectileMovement::EProjectileMeleeHitReaction, UnkReflType>::object, "CCharClassProjectileMovement::EProjectileMeleeHitReaction", fn_7100ac05ac, fn_7100ac0400);
    fn_710009ec00(&g_unk_7172755380, &base::reflection::TypeObject<CCharClassProjectileMovement::EProjectileMeleeHitReaction, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<CCharClassProjectileMovement::EProjectileMeleeHitReaction, UnkReflType>::object, g_unk_7172755388, fn_7100ac1844, g_unk_71727553a8, fn_7100ac1850);
    fn_7100ac0730();
    fn_710009ec00(&g_unk_71727553c8, &g_unk_71727553f0);
}

void CCharClassEnemyMovement_InitStatics() {
    InitHeader(g_unk_717273a448);
    InitEnum(&base::reflection::TypeObject<CCharClassEnemyMovement::ETurn180Mode, UnkReflType>::object, "CCharClassEnemyMovement::ETurn180Mode", fn_7100956118, fn_7100955f6c);
    fn_710009ec00(&g_unk_717273a3f8, &base::reflection::TypeObject<CCharClassEnemyMovement::ETurn180Mode, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<CCharClassEnemyMovement::ETurn180Mode, UnkReflType>::object, g_unk_717273a400, fn_710096501c, g_unk_717273a420, fn_7100965028);
    fn_710095629c();
    fn_710009ec00(&g_unk_717273a440, &g_unk_717273a468);
}

void CCharClassNavMeshItemComponent_InitStatics() {
    InitHeader(g_unk_717273db38);
    InitEnum(&base::reflection::TypeObject<ENavMeshItemType, UnkReflType>::object, "ENavMeshItemType", fn_71009bb50c, fn_71009bb360);
    fn_710009ec00(&g_unk_717273dae8, &base::reflection::TypeObject<ENavMeshItemType, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<ENavMeshItemType, UnkReflType>::object, g_unk_717273daf0, fn_71009bbdc0, g_unk_717273db10, fn_71009bbdcc);
    fn_71009bb690();
    fn_710009ec00(&g_unk_717273db30, &g_unk_717273db58);
}

