// Copies of fn_710035d230 (src/game/SDeathImpactDisplacement/fn_710035d230.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_7100a135f0, fn_7100a17b30, fn_7100a4f6d0.
// Static initialiser of the unit of the ECutPathMode, EXpawnAngPolicy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "../../game_s7/UnkStatics_710035d230.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

extern UnkStatics_710035d230 g_unk_717274bb60 __attribute__((visibility("hidden")));
extern UnkStatics_710035d230 g_unk_7172744b00 __attribute__((visibility("hidden")));
extern UnkStatics_710035d230 g_unk_7172744158 __attribute__((visibility("hidden")));
namespace navmesh { enum class ENavMeshGroup : s32; }
template <> UnkEnumType base::reflection::TypeObject<navmesh::ENavMeshGroup, UnkEnumType>::object asm("g_type_navmesh_ENavMeshGroup");
enum class ECaterzillaSpawnPointDir : s32;
template <> UnkEnumType base::reflection::TypeObject<ECaterzillaSpawnPointDir, UnkEnumType>::object asm("g_type_ECaterzillaSpawnPointDir");
enum class ESwifterSpawnGroupDirection : s32;
template <> UnkEnumType base::reflection::TypeObject<ESwifterSpawnGroupDirection, UnkEnumType>::object asm("g_type_ESwifterSpawnGroupDirection");
void fn_710035c5fc(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100a4e400();
void fn_7100a15414();
void fn_7100a11ab0();
extern char g_unk_717274b9b0[];
extern char g_unk_7172744950[];
extern char g_unk_7172743fa8[];
extern TypeConverter g_unk_717274b9b8;
extern TypeConverter g_unk_7172744958;
extern TypeConverter g_unk_7172743fb0;
extern TypeConverter g_unk_717274b9d8;
extern TypeConverter g_unk_7172744978;
extern TypeConverter g_unk_7172743fd0;
void fn_7100a4f4bc(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a17928(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a13384(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a4f4c8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a17934(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a13390(void* dst, const void* src) __attribute__((visibility("hidden")));
namespace CForbiddenEdgesLogicAction { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CForbiddenEdgesLogicAction::EState, UnkEnumType>::object asm("g_type_CForbiddenEdgesLogicAction_EState");
enum class ECaterzillaSpawnPointOrder : s32;
template <> UnkEnumType base::reflection::TypeObject<ECaterzillaSpawnPointOrder, UnkEnumType>::object asm("g_type_ECaterzillaSpawnPointOrder");
enum class ESwifterSpawnGroupSpawnMode : s32;
template <> UnkEnumType base::reflection::TypeObject<ESwifterSpawnGroupSpawnMode, UnkEnumType>::object asm("g_type_ESwifterSpawnGroupSpawnMode");
void fn_710035c9e8(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100a4e7ec();
void fn_7100a156e0();
void fn_7100a11d7c();
extern char g_unk_717274bb10[];
extern char g_unk_7172744ab0[];
extern char g_unk_7172744108[];
extern TypeConverter g_unk_717274bb18;
extern TypeConverter g_unk_7172744ab8;
extern TypeConverter g_unk_7172744110;
extern TypeConverter g_unk_717274bb38;
extern TypeConverter g_unk_7172744ad8;
extern TypeConverter g_unk_7172744130;
void fn_7100a4f4d4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a17940(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a1339c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a4f4e0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a1794c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a133a8(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_717274bb58[];
extern char g_unk_7172744af8[];
extern char g_unk_7172744150[];

void fn_7100a11bfc(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100a11ec8(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100a15560(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100a1588c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100a4e66c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100a4e938(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void CSwifterSpawnGroupComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172744158.ids);
    InitEnum(&base::reflection::TypeObject<ESwifterSpawnGroupDirection, UnkEnumType>::object, "ESwifterSpawnGroupDirection", fn_7100a11bfc, fn_7100a11ab0,
             g_unk_7172743fa8, &g_unk_7172743fb0, fn_7100a13384, &g_unk_7172743fd0, fn_7100a13390);
    InitEnum(&base::reflection::TypeObject<ESwifterSpawnGroupSpawnMode, UnkEnumType>::object, "ESwifterSpawnGroupSpawnMode", fn_7100a11ec8, fn_7100a11d7c,
             g_unk_7172744108, &g_unk_7172744110, fn_7100a1339c, &g_unk_7172744130, fn_7100a133a8);
    fn_7100a1204c();
    fn_710009ec00(g_unk_7172744150, g_unk_7172744158.field_0x20);
}

void fn_7100a17b30() {
    InitHeaderIds(&g_unk_7172744b00.ids);
    InitEnum(&base::reflection::TypeObject<ECaterzillaSpawnPointDir, UnkEnumType>::object, "ECaterzillaSpawnPointDir", fn_7100a15560, fn_7100a15414,
             g_unk_7172744950, &g_unk_7172744958, fn_7100a17928, &g_unk_7172744978, fn_7100a17934);
    InitEnum(&base::reflection::TypeObject<ECaterzillaSpawnPointOrder, UnkEnumType>::object, "ECaterzillaSpawnPointOrder", fn_7100a1588c, fn_7100a156e0,
             g_unk_7172744ab0, &g_unk_7172744ab8, fn_7100a17940, &g_unk_7172744ad8, fn_7100a1794c);
    fn_7100a15a10();
    fn_710009ec00(g_unk_7172744af8, g_unk_7172744b00.field_0x20);
}

void fn_7100a4f6d0() {
    InitHeaderIds(&g_unk_717274bb60.ids);
    InitEnum(&base::reflection::TypeObject<navmesh::ENavMeshGroup, UnkEnumType>::object, "navmesh::ENavMeshGroup", fn_7100a4e66c, fn_7100a4e400,
             g_unk_717274b9b0, &g_unk_717274b9b8, fn_7100a4f4bc, &g_unk_717274b9d8, fn_7100a4f4c8);
    InitEnum(&base::reflection::TypeObject<CForbiddenEdgesLogicAction::EState, UnkEnumType>::object, "CForbiddenEdgesLogicAction::EState", fn_7100a4e938, fn_7100a4e7ec,
             g_unk_717274bb10, &g_unk_717274bb18, fn_7100a4f4d4, &g_unk_717274bb38, fn_7100a4f4e0);
    fn_7100a4eabc();
    fn_710009ec00(g_unk_717274bb58, g_unk_717274bb60.field_0x20);
}

