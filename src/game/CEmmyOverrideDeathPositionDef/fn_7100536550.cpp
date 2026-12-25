// Static initialiser of the unit of EIceMode, EMinimapMode,
// CEmmyAIComponent::ETargetPerceptionType and others: the header ids, then the unit's own statics
// and registrations (helpers in UnkStaticInitS7.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/UnkTUProperty.h"
#include "game_s2/UnkChargeComponent.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_7100536550 {
    HeaderIds ids;
    u8 pad_0x18[0x18];
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    StrIdBase field_0x40;
    StrIdBase field_0x48;
    StrIdBase field_0x50;
    StrIdBase field_0x58;
    StrIdBase field_0x60;
    StrIdBase field_0x68;
    StrIdBase field_0x70;
    StrIdBase field_0x78;
    StrIdBase field_0x80;
    StrIdBase field_0x88;
    StrIdBase field_0x90;
    StrIdBase field_0x98;
    StrIdBase field_0xa0;
    StrIdBase field_0xa8;
    StrIdBase field_0xb0;
    StrIdBase field_0xb8;
    StrIdBase field_0xc0;
    StrIdBase field_0xc8;
    StrIdBase field_0xd0;
    StrIdBase field_0xd8;
    UnkFilePathStrIdBase field_0xe0;
    UnkFilePathStrIdBase field_0xe8;
    UnkFilePathStrIdBase field_0xf0;
    UnkFilePathStrIdBase field_0xf8;
    UnkFilePathStrIdBase field_0x100;
    UnkFilePathStrIdBase field_0x108;
    UnkFilePathStrIdBase field_0x110;
    UnkFilePathStrIdBase field_0x118;
    UnkFilePathStrIdBase field_0x120;
    UnkFilePathStrIdBase field_0x128;
    UnkFilePathStrIdBase field_0x130;
    UnkFilePathStrIdBase field_0x138;
    UnkFilePathStrIdBase field_0x140;
    UnkFilePathStrIdBase field_0x148;
    UnkFilePathStrIdBase field_0x150;
    UnkFilePathStrIdBase field_0x158;
    StrIdBase field_0x160;
    StrIdBase field_0x168;
    StrIdBase field_0x170;
    StrIdBase field_0x178;
    StrIdBase field_0x180;
    StrIdBase field_0x188;
    StrIdBase field_0x190;
    StrIdBase field_0x198;
    StrIdBase field_0x1a0;
    StrIdBase field_0x1a8;
    StrIdBase field_0x1b0;
    StrIdBase field_0x1b8;
    StrIdBase field_0x1c0;
    StrIdBase field_0x1c8;
    StrIdBase field_0x1d0;
    StrIdBase field_0x1d8;
    StrIdBase field_0x1e0;
    StrIdBase field_0x1e8;
    StrIdBase field_0x1f0;
    StrIdBase field_0x1f8;
    u8 pad_0x200[0x1d8];
    StrIdBase field_0x3d8[3];
    u8 pad_0x3f0[0x150];
    u8 field_0x540[8];
    u8 pad_0x548[0x130];
    u8 field_0x678[8];
    u8 pad_0x680[0x130];
    u8 field_0x7b0[8];
    u8 pad_0x7b8[0x130];
    u8 field_0x8e8[8];
    u8 pad_0x8f0[0x130];
    u8 field_0xa20[8];
};
extern UnkStatics_7100536550 g_unk_71726e1f30 __attribute__((visibility("hidden")));
extern TypeConverter g_unk_71726dfb00;
extern TypeConverter g_unk_71726dfb20;
void fn_710055c3d8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710055c3e4(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class EIceMode : s32;
template <> UnkEnumType base::reflection::TypeObject<EIceMode, UnkEnumType>::object asm("g_type_EIceMode");
extern char g_unk_71726dfaf8[];
void fn_7100531314(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71005311c8();
extern TypeConverter g_unk_71726dfc60;
extern TypeConverter g_unk_71726dfc80;
void fn_710055c3f0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710055c3fc(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class EMinimapMode : s32;
template <> UnkEnumType base::reflection::TypeObject<EMinimapMode, UnkEnumType>::object asm("g_type_EMinimapMode");
extern char g_unk_71726dfc58[];
void fn_7100531760(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100531494();
extern TypeConverter g_unk_71726dfdc0;
extern TypeConverter g_unk_71726dfde0;
void fn_710055c408(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710055c414(void* dst, const void* src) __attribute__((visibility("hidden")));
namespace CEmmyAIComponent { enum class ETargetPerceptionType : s32; }
template <> UnkEnumType base::reflection::TypeObject<CEmmyAIComponent::ETargetPerceptionType, UnkEnumType>::object asm("g_unk_71726dfca0");
extern char g_unk_71726dfdb8[];
void fn_7100531a8c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71005318e0();
extern UnkPropertyEx<> g_unk_71726dfe00;
extern char g_unk_71726dfe40[];
extern char g_unk_71726dfe41[];
UnkEnumType* fn_71005321d8();
extern char g_unk_71726dfe42[];
UnkEnumType* fn_71005322b4();
extern char g_unk_71726dfe43[];
UnkEnumType* fn_7100532390();
extern char g_unk_71726dfe44[];
UnkEnumType* fn_710053246c();
extern UnkEnumType g_unk_71726dfe48;
void fn_71005328cc(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100532548();
extern char g_unk_71726dff80[];
extern char g_unk_71726dff81[];
UnkEnumType* fn_7100532a50();
extern UnkEnumType g_unk_71726dff88;
void fn_7100532eb0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100532b2c();
extern char g_unk_71726e00c0[];
extern char g_unk_71726e00c1[];
UnkEnumType* fn_7100533034();
extern UnkEnumType g_type_CRntVector_std_unique_ptr_CEmmyOverrideDeathPositionDef;
void fn_7100533110(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726e0238[];
extern TypeConverter g_unk_71726e0240;
void fn_710055d690(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726e0260[];
extern char g_unk_71726e0261[];
UnkEnumType* fn_7100533ad8();
extern char g_unk_71726e0262[];
UnkEnumType* fn_7100533bb4();
extern char g_unk_71726e0263[];
UnkEnumType* fn_7100533c90();
extern char g_unk_71726e0264[];
UnkEnumType* fn_7100533d6c();
extern UnkEnumType g_unk_71726e0268;
void fn_71005341cc(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100533e48();
extern char g_unk_71726e03a0[];
extern char g_unk_71726e03a1[];
UnkEnumType* fn_7100534350();
extern UnkEnumType g_unk_71726e03a8;
void fn_71005347b0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_710053442c();
extern char g_unk_71726e04e0[];
extern char g_unk_71726e04e1[];
UnkEnumType* fn_7100534934();
extern UnkEnumType g_type_CRntVector_std_unique_ptr_CEmmyAutoForbiddenEdgesDef;
void fn_7100534a10(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726e0658[];
extern TypeConverter g_unk_71726e0660;
void fn_710055e90c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726e0680[];
extern char g_unk_71726e0681[];
UnkEnumType* fn_7100535334();
extern char g_unk_71726e0682[];
UnkEnumType* fn_7100535410();
extern char g_unk_71726e0683[];
UnkEnumType* fn_71005354ec();
extern char g_unk_71726e0684[];
UnkEnumType* fn_71005355c8();
extern UnkEnumType g_unk_71726e0688;
void fn_7100535a28(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_71005356a4();
extern char g_unk_71726e07c0[];
extern char g_unk_71726e07c1[];
UnkEnumType* fn_7100535bac();
extern UnkEnumType g_unk_71726e07c8;
void fn_710053600c(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100535c88();
extern char g_unk_71726e0900[];
extern char g_unk_71726e0901[];
UnkEnumType* fn_7100536190();
extern UnkEnumType g_type_CRntVector_std_unique_ptr_CEmmyAutoGlobalSmartLinkDef;
void fn_710053626c(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726e0a78[];
extern TypeConverter g_unk_71726e0a80;
void fn_710055fb88(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100536450(void*) __attribute__((visibility("hidden")));  // the array's destructor
extern char g_unk_71726e0aa0[];
extern void* g_unk_7101a48b50[];
extern char g_unk_71726e0bb1[];
extern StrIdBase g_unk_71726e0bb8;

void fn_7100536550() {
    InitHeaderIds(&g_unk_71726e1f30.ids);
    InitEnum(&base::reflection::TypeObject<EIceMode, UnkEnumType>::object, "EIceMode", fn_7100531314, fn_71005311c8, g_unk_71726dfaf8, &g_unk_71726dfb00, fn_710055c3d8, &g_unk_71726dfb20, fn_710055c3e4);
    InitEnum(&base::reflection::TypeObject<EMinimapMode, UnkEnumType>::object, "EMinimapMode", fn_7100531760, fn_7100531494, g_unk_71726dfc58, &g_unk_71726dfc60, fn_710055c3f0, &g_unk_71726dfc80, fn_710055c3fc);
    InitEnum(&base::reflection::TypeObject<CEmmyAIComponent::ETargetPerceptionType, UnkEnumType>::object, "CEmmyAIComponent::ETargetPerceptionType", fn_7100531a8c, fn_71005318e0, g_unk_71726dfdb8, &g_unk_71726dfdc0, fn_710055c408, &g_unk_71726dfde0, fn_710055c414);
    InitPropertyEx(&g_unk_71726dfe00, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "EMMY_RANGE_TUTO_IDX", TypeOf<base::reflection::ValueType<s32>>(), fn_71004fd2cc, fn_71004fa3b8);
    fn_7100531c10();
    fn_710009ec00(g_unk_71726dfe40, g_unk_71726e1f30.field_0x540);
    fn_710009ec00(g_unk_71726dfe41, fn_71005321d8());
    fn_710009ec00(g_unk_71726dfe42, fn_71005322b4());
    fn_710009ec00(g_unk_71726dfe43, fn_7100532390());
    fn_710009ec00(g_unk_71726dfe44, fn_710053246c());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CEmmyOverrideDeathPositionDef>>>::TKeyElementIterator::value_type", true);
        fn_71005328cc(&g_unk_71726dfe48, n, &g_unk_7101d5e2e0, nullptr, fn_7100532548, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726dfe48, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726dff80, &g_unk_71726dfe48);
    fn_710009ec00(g_unk_71726dff81, fn_7100532a50());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CEmmyOverrideDeathPositionDef>>>::TKeyElementConstIterator::value_type", true);
        fn_7100532eb0(&g_unk_71726dff88, n, &g_unk_7101d5e2e0, nullptr, fn_7100532b2c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726dff88, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726e00c0, &g_unk_71726dff88);
    fn_710009ec00(g_unk_71726e00c1, fn_7100533034());
    {
        CStrId n("base::global::CRntVector<std::unique_ptr<CEmmyOverrideDeathPositionDef>>", true);
        fn_7100533110(&g_type_CRntVector_std_unique_ptr_CEmmyOverrideDeathPositionDef, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_std_unique_ptr_CEmmyOverrideDeathPositionDef, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726e0238, &g_type_CRntVector_std_unique_ptr_CEmmyOverrideDeathPositionDef);
    InitConversion(&g_unk_71726e0240, fn_71005322b4, fn_71005321d8, fn_710055d690);
    fn_71005332f4();
    fn_710009ec00(g_unk_71726e0260, g_unk_71726e1f30.field_0x678);
    fn_710009ec00(g_unk_71726e0261, fn_7100533ad8());
    fn_710009ec00(g_unk_71726e0262, fn_7100533bb4());
    fn_710009ec00(g_unk_71726e0263, fn_7100533c90());
    fn_710009ec00(g_unk_71726e0264, fn_7100533d6c());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CEmmyAutoForbiddenEdgesDef>>>::TKeyElementIterator::value_type", true);
        fn_71005341cc(&g_unk_71726e0268, n, &g_unk_7101d5e2e0, nullptr, fn_7100533e48, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726e0268, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726e03a0, &g_unk_71726e0268);
    fn_710009ec00(g_unk_71726e03a1, fn_7100534350());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CEmmyAutoForbiddenEdgesDef>>>::TKeyElementConstIterator::value_type", true);
        fn_71005347b0(&g_unk_71726e03a8, n, &g_unk_7101d5e2e0, nullptr, fn_710053442c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726e03a8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726e04e0, &g_unk_71726e03a8);
    fn_710009ec00(g_unk_71726e04e1, fn_7100534934());
    {
        CStrId n("base::global::CRntVector<std::unique_ptr<CEmmyAutoForbiddenEdgesDef>>", true);
        fn_7100534a10(&g_type_CRntVector_std_unique_ptr_CEmmyAutoForbiddenEdgesDef, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_std_unique_ptr_CEmmyAutoForbiddenEdgesDef, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726e0658, &g_type_CRntVector_std_unique_ptr_CEmmyAutoForbiddenEdgesDef);
    InitConversion(&g_unk_71726e0660, fn_7100533bb4, fn_7100533ad8, fn_710055e90c);
    fn_7100534bf4();
    fn_710009ec00(g_unk_71726e0680, g_unk_71726e1f30.field_0x7b0);
    fn_710009ec00(g_unk_71726e0681, fn_7100535334());
    fn_710009ec00(g_unk_71726e0682, fn_7100535410());
    fn_710009ec00(g_unk_71726e0683, fn_71005354ec());
    fn_710009ec00(g_unk_71726e0684, fn_71005355c8());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CEmmyAutoGlobalSmartLinkDef>>>::TKeyElementIterator::value_type", true);
        fn_7100535a28(&g_unk_71726e0688, n, &g_unk_7101d5e2e0, nullptr, fn_71005356a4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726e0688, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726e07c0, &g_unk_71726e0688);
    fn_710009ec00(g_unk_71726e07c1, fn_7100535bac());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CEmmyAutoGlobalSmartLinkDef>>>::TKeyElementConstIterator::value_type", true);
        fn_710053600c(&g_unk_71726e07c8, n, &g_unk_7101d5e2e0, nullptr, fn_7100535c88, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726e07c8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726e0900, &g_unk_71726e07c8);
    fn_710009ec00(g_unk_71726e0901, fn_7100536190());
    {
        CStrId n("base::global::CRntVector<std::unique_ptr<CEmmyAutoGlobalSmartLinkDef>>", true);
        fn_710053626c(&g_type_CRntVector_std_unique_ptr_CEmmyAutoGlobalSmartLinkDef, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_std_unique_ptr_CEmmyAutoGlobalSmartLinkDef, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726e0a78, &g_type_CRntVector_std_unique_ptr_CEmmyAutoGlobalSmartLinkDef);
    InitConversion(&g_unk_71726e0a80, fn_7100535410, fn_7100535334, fn_710055fb88);
    InitClassId(&g_unk_71726e1f30.field_0x30, "EmmyAI");
    InitId(&g_unk_71726e1f30.field_0x38, "Character_Tunnel");
    InitId(&g_unk_71726e1f30.field_0x40, "floorslide");
    InitId(&g_unk_71726e1f30.field_0x48, "floorslide_extended");
    InitId(&g_unk_71726e1f30.field_0x50, "floorslide_2m");
    InitId(&g_unk_71726e1f30.field_0x58, "stagger_tile_blocker");
    InitId(&g_unk_71726e1f30.field_0x60, "head");
    InitId(&g_unk_71726e1f30.field_0x68, "collision_head");
    InitId(&g_unk_71726e1f30.field_0x70, "Emmy");
    InitId(&g_unk_71726e1f30.field_0x78, "EmmyFreeze");
    InitId(&g_unk_71726e1f30.field_0x80, "EmmyDead");
    InitId(&g_unk_71726e1f30.field_0x88, "EmmyImpact");
    InitId(&g_unk_71726e1f30.field_0x90, "EmmyStagger");
    InitId(&g_unk_71726e1f30.field_0x98, "groundstagger");
    InitId(&g_unk_71726e1f30.field_0xa0, "ceilingstagger");
    InitId(&g_unk_71726e1f30.field_0xa8, "recalculate_route");
    InitId(&g_unk_71726e1f30.field_0xb0, "stagger_blocker_left");
    InitId(&g_unk_71726e1f30.field_0xb8, "stagger_blocker_right");
    InitId(&g_unk_71726e1f30.field_0xc0, "stagger_blocker_left_2m");
    InitId(&g_unk_71726e1f30.field_0xc8, "stagger_blocker_right_2m");
    InitId(&g_unk_71726e1f30.field_0xd0, "PlayerStalling");
    InitId(&g_unk_71726e1f30.field_0xd8, "TunnelWalk");
    InitPathId(&g_unk_71726e1f30.field_0xe0, "actors/emmyprototype02/emmy_loop_chat.wav");
    InitPathId(&g_unk_71726e1f30.field_0xe8, "actors/emmyprototype02/emmy_loop_empty.wav");
    InitPathId(&g_unk_71726e1f30.field_0xf0, "actors/emmyprototype02/emmy_loop.wav");
    InitPathId(&g_unk_71726e1f30.field_0xf8, "actors/emmyprototype02/emmy_loop_low.wav");
    InitPathId(&g_unk_71726e1f30.field_0x100, "gui/silence.wav");
    InitPathId(&g_unk_71726e1f30.field_0x108, "actors/manicminer/mm_servo_b_02.wav");
    InitPathId(&g_unk_71726e1f30.field_0x110, "actors/emmy/beep_high.wav");
    InitPathId(&g_unk_71726e1f30.field_0x118, "generic/ice_unfreeze_end_02.wav");
    InitPathId(&g_unk_71726e1f30.field_0x120, "actors/emmy/emmy_trackbeep.wav");
    InitPathId(&g_unk_71726e1f30.field_0x128, "generic/scanpulse_ok.wav");
    InitPathId(&g_unk_71726e1f30.field_0x130, "vibrations/actors/emmyprototype02/emmy_location_pulses.bnvib");
    InitPathId(&g_unk_71726e1f30.field_0x138, "vibrations/actors/emmyprototype02/emmy_location_continuous.bnvib");
    InitPathId(&g_unk_71726e1f30.field_0x140, "vibrations/actors/emmyprototype02/emmy_loop.bnvib");
    InitPathId(&g_unk_71726e1f30.field_0x148, "vibrations/actors/emmyprototype02/emmy_loop_chat.bnvib");
    InitPathId(&g_unk_71726e1f30.field_0x150, "vibrations/actors/emmyprototype02/emmy_searchpulse.bnvib");
    InitPathId(&g_unk_71726e1f30.field_0x158, "actors/characters/emmy/fx/detected.bcptl");
    InitId(&g_unk_71726e1f30.field_0x160, "LM_EmmyCaveStartGoAwayHack");
    InitId(&g_unk_71726e1f30.field_0x168, "MagnetSurface");
    InitId(&g_unk_71726e1f30.field_0x170, "NewPatrolRoute");
    InitId(&g_unk_71726e1f30.field_0x178, "sState");
    InitId(&g_unk_71726e1f30.field_0x180, "DeathWait");
    InitId(&g_unk_71726e1f30.field_0x188, "boss");
    InitId(&g_unk_71726e1f30.field_0x190, "Event log when Boss is defeated");
    InitId(&g_unk_71726e1f30.field_0x198, "DefeatedBossID");
    InitId(&g_unk_71726e1f30.field_0x1a0, "s010_cave");
    InitId(&g_unk_71726e1f30.field_0x1a8, "s020_magma");
    InitId(&g_unk_71726e1f30.field_0x1b0, "s030_baselab");
    InitId(&g_unk_71726e1f30.field_0x1b8, "s040_aqua");
    InitId(&g_unk_71726e1f30.field_0x1c0, "s050_forest");
    InitId(&g_unk_71726e1f30.field_0x1c8, "s060_quarantine");
    InitId(&g_unk_71726e1f30.field_0x1d0, "s070_basesanc");
    InitId(&g_unk_71726e1f30.field_0x1d8, "s080_shipyard");
    InitId(&g_unk_71726e1f30.field_0x1e0, "s090_skybase");
    InitId(&g_unk_71726e1f30.field_0x1e8, "Ability");
    InitId(&g_unk_71726e1f30.field_0x1f0, "Event log when ability is obtained");
    InitId(&g_unk_71726e1f30.field_0x1f8, "ObtainedAbilityID");
    new (&g_unk_71726e1f30.field_0x3d8[0]) StrIdBase("collision_head", true);
    new (&g_unk_71726e1f30.field_0x3d8[1]) StrIdBase("collision_torso", true);
    new (&g_unk_71726e1f30.field_0x3d8[2]) StrIdBase("collision_pelvis", true);
    __cxa_atexit(fn_7100536450, nullptr, g_unk_7101a19000);
    fn_7100537bf4();
    fn_710009ec00(g_unk_71726e0aa0, g_unk_71726e1f30.field_0x8e8);
    InitTunable(&g_tunable_emmy_ai_component, fn_7100136ecc, g_unk_7101a48b50, fn_7100075104);
    fn_710053b934();
    fn_710009ec00(g_unk_71726e0bb1, g_unk_71726e1f30.field_0xa20);
    InitId(&g_unk_71726e0bb8, "TargetPosition");
}
