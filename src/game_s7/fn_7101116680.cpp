// Static initialiser of the unit of ELOSMode, ELOSCheckLevel, CAIComponent::PathLimitSelectionMode
// and others: the header ids, then the unit's own statics and registrations (helpers in
// UnkStaticInitS7.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/UnkTU2702.h"
#include "game/UnkTUInit.h"

using namespace unk_static_init;
#include "base/reflection/TypeObject.h"
enum class ELOSMode : s32;
template <> base::reflection::CType base::reflection::TypeObject<ELOSMode>::object asm("g_type_ELOSMode");

struct UnkStatics_7101116680 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    UnkFilePathStrIdBase field_0x28;
    StrIdBase field_0x30;
    UnkFilePathStrIdBase field_0x38;
    StrIdBase field_0x40;
    UnkFilePathStrIdBase field_0x48;
    UnkFilePathStrIdBase field_0x50;
    StrIdBase field_0x58;
    StrIdBase field_0x60;
    StrIdBase field_0x68;
    StrIdBase field_0x70;
    StrIdBase field_0x78;
    StrIdBase field_0x80;
    StrIdBase field_0x88;
    UnkFilePathStrIdBase field_0x90;
    UnkFilePathStrIdBase field_0x98;
    StrIdBase field_0xa0;
    u8 pad_0xa8[0x58];
    f32 field_0x100;
    f32 field_0x104;
    bool field_0x108;
    u8 pad_0x109[0x37];
    u8 field_0x140[8];
    u8 pad_0x148[0x98];
    u8 field_0x1e0[8];
};
void fn_71010f48b0(void* self);  // its destructor, as registered
extern TypeConverter g_unk_7172a05640;
extern TypeConverter g_unk_7172a05660;
void fn_71011121f0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71011121fc(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_7172a05638[];
void fn_71010f4e10(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71010f4c04();
extern TypeConverter g_unk_7172a057a0;
extern TypeConverter g_unk_7172a057c0;
void fn_7101112208(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7101112214(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class ELOSCheckLevel : s32;
template <> UnkEnumType base::reflection::TypeObject<ELOSCheckLevel, UnkEnumType>::object asm("g_type_ELOSCheckLevel");
extern char g_unk_7172a05798[];
void fn_71010f531c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71010f4f90();
extern TypeConverter g_unk_7172a05900;
extern TypeConverter g_unk_7172a05920;
void fn_7101112220(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710111222c(void* dst, const void* src) __attribute__((visibility("hidden")));
namespace CAIComponent { enum class PathLimitSelectionMode : s32; }
template <> UnkEnumType base::reflection::TypeObject<CAIComponent::PathLimitSelectionMode, UnkEnumType>::object asm("g_type_CAIComponent_PathLimitSelectionMode");
extern char g_unk_7172a058f8[];
void fn_71010f57c8(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71010f549c();
extern char g_unk_7172a05940[];
UnkEnumType* fn_71010f5948();
extern char g_unk_7172a05941[];
UnkEnumType* fn_71010f5a24();
extern UnkEnumType g_unk_7172a05948;
void fn_71010f5e84(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_71010f5b00();
extern char g_unk_7172a05a80[];
extern char g_unk_7172a05a81[];
UnkEnumType* fn_71010f6008();
extern UnkEnumType g_unk_7172a05a88;
void fn_71010f6468(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_71010f60e4();
extern char g_unk_7172a05bc0[];
extern char g_unk_7172a05bc1[];
UnkEnumType* fn_71010f65ec();
extern UnkEnumType g_type_CRntVector_SFallBackPath;
void fn_71010f66c8(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_7172a05d38[];
extern UnkEnumType g_type_SFallBackPath;
void fn_71010f69c8(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_71010f68bc();
extern char g_unk_7172a05e78[];
extern char g_unk_7172a05e79[];

void fn_7101116680() {
    InitHeaderIds(&g_unk_7172a062c0.ids);
    g_unk_7172a062c0.field_0x100 = -1.0f;
    g_unk_7172a062c0.field_0x104 = -1.0f;
    g_unk_7172a062c0.field_0x108 = true;
    InitId(&g_unk_7172a062c0.field_0x18, "short");
    InitId(&g_unk_7172a062c0.field_0x20, "crazy");
    InitPathId(&g_unk_7172a062c0.field_0x28, "system/fx/generic/stuncounter.bcptl");
    InitId(&g_unk_7172a062c0.field_0x30, "push");
    InitPathId(&g_unk_7172a062c0.field_0x38, "system/fx/generic/stun.bcptl");
    InitId(&g_unk_7172a062c0.field_0x40, ".OnSpawned");
    InitPathId(&g_unk_7172a062c0.field_0x48, "timelines/x_transformation/fx/splash_impact.bcmdl");
    InitPathId(&g_unk_7172a062c0.field_0x50, "timelines/x_transformation/fx/splash_impact.bcmdl");
    InitId(&g_unk_7172a062c0.field_0x58, "splash_impact1");
    InitId(&g_unk_7172a062c0.field_0x60, "splash_impact2");
    InitId(&g_unk_7172a062c0.field_0x68, "relax");
    InitId(&g_unk_7172a062c0.field_0x70, "Angle");
    InitId(&g_unk_7172a062c0.field_0x78, "fFleeTime");
    InitId(&g_unk_7172a062c0.field_0x80, "Character");
    InitId(&g_unk_7172a062c0.field_0x88, "DoorBlocker");
    [] {
        UnkIdValue items[] = {
            {UnkStrIdTmp("deathparticles", true), 2},
            {UnkStrIdTmp("deathparticles_melee", true), 2},
            {UnkStrIdTmp("deathparticles_barelyfrozen", true), 2},
            {UnkStrIdTmp("deathparticles_speedbooster", true), 1},
            {UnkStrIdTmp("deathparticles_shinespark", true), 1},
            {UnkStrIdTmp("deathparticles_01", true), 0},
            {UnkStrIdTmp("deathparticles_02", true), 0},
            {UnkStrIdTmp("deathparticles_03", true), 0},
            {UnkStrIdTmp("deathparticles_04", true), 0},
            {UnkStrIdTmp("deathparticles_05", true), 0},
        };
        fn_71010f41a0(reinterpret_cast<UnkIdValueTable_l0f41a0*>(&g_unk_7172a062c0.field_0x140),
                      {reinterpret_cast<const UnkIdValue_l0f41a0*>(items), 10});
    }();
    __cxa_atexit(fn_71010f48b0, &g_unk_7172a062c0.field_0x140, g_unk_7101a19000);
    InitPathId(&g_unk_7172a062c0.field_0x90, "actors/characters/samus/fx/enemyimpact.bcptl");
    InitPathId(&g_unk_7172a062c0.field_0x98, "actors/characters/samus/fx/enemyimpact_big.bcptl");
    InitId(&g_unk_7172a062c0.field_0xa0, "CAIComponent::BlindAttack");
    InitEnum(&reinterpret_cast<UnkEnumType&>(base::reflection::TypeObject<ELOSMode>::object), "ELOSMode", fn_71010f4e10, fn_71010f4c04,
             g_unk_7172a05638, &g_unk_7172a05640, fn_71011121f0, &g_unk_7172a05660, fn_71011121fc);
    InitEnum(&base::reflection::TypeObject<ELOSCheckLevel, UnkEnumType>::object, "ELOSCheckLevel", fn_71010f531c, fn_71010f4f90, g_unk_7172a05798, &g_unk_7172a057a0, fn_7101112208, &g_unk_7172a057c0, fn_7101112214);
    InitEnum(&base::reflection::TypeObject<CAIComponent::PathLimitSelectionMode, UnkEnumType>::object, "CAIComponent::PathLimitSelectionMode", fn_71010f57c8, fn_71010f549c, g_unk_7172a058f8, &g_unk_7172a05900, fn_7101112220, &g_unk_7172a05920, fn_710111222c);
    fn_710009ec00(g_unk_7172a05940, fn_71010f5948());
    fn_710009ec00(g_unk_7172a05941, fn_71010f5a24());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<SFallBackPath>>::TKeyElementIterator::value_type", true);
        fn_71010f5e84(&g_unk_7172a05948, n, &g_unk_7101d5e2e0, nullptr, fn_71010f5b00, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172a05948, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172a05a80, &g_unk_7172a05948);
    fn_710009ec00(g_unk_7172a05a81, fn_71010f6008());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<SFallBackPath>>::TKeyElementConstIterator::value_type", true);
        fn_71010f6468(&g_unk_7172a05a88, n, &g_unk_7101d5e2e0, nullptr, fn_71010f60e4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172a05a88, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172a05bc0, &g_unk_7172a05a88);
    fn_710009ec00(g_unk_7172a05bc1, fn_71010f65ec());
    {
        CStrId n("base::global::CRntVector<SFallBackPath>", true);
        fn_71010f66c8(&g_type_CRntVector_SFallBackPath, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_SFallBackPath, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172a05d38, &g_type_CRntVector_SFallBackPath);
    {
        CStrId n("SFallBackPath", true);
        fn_71010f69c8(&g_type_SFallBackPath, n, nullptr, nullptr, fn_71010f68bc, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_SFallBackPath, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172a05e78, &g_type_SFallBackPath);
    fn_71010f6b50();
    fn_710009ec00(g_unk_7172a05e79, g_unk_7172a062c0.field_0x1e0);
}
