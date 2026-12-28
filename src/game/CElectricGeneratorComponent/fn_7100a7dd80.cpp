// Copies of fn_71002d4770 (src/game/animtree/CAnimatedNodeDef/fn_71002d4770.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_7100a7dd80, fn_71009b6e00, fn_71009c68e0.
// Static initialiser of the unit of the animtree::CAnimatedNodeDef::EAnimNodeType.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "../../game_s7/UnkStatics_71002d4770.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"
#include "game/animtree/CAnimatedNodeDef.h"

using namespace unk_static_init;

extern UnkStatics_71002d4770 g_unk_7172750198 __attribute__((visibility("hidden")));
extern UnkStatics_71002d4770 g_unk_717273f0b8 __attribute__((visibility("hidden")));
extern UnkStatics_71002d4770 g_unk_717273d180 __attribute__((visibility("hidden")));
extern char g_unk_7172750030[];
extern char g_unk_717273ef50[];
extern char g_unk_717273d018[];
namespace CElectricGeneratorComponent { enum class EBlackOutZone : s32; }
template <> UnkEnumType base::reflection::TypeObject<CElectricGeneratorComponent::EBlackOutZone, UnkEnumType>::object asm("g_type_CElectricGeneratorComponent_EBlackOutZone");
namespace CNavMeshItemStage { enum class ESide : s32; }
template <> UnkEnumType base::reflection::TypeObject<CNavMeshItemStage::ESide, UnkEnumType>::object asm("g_unk_717273ef58");
namespace CSideEnemyMovement { enum class EDir : s32; }
template <> UnkEnumType base::reflection::TypeObject<CSideEnemyMovement::EDir, UnkEnumType>::object asm("g_type_CSideEnemyMovement_EDir");
void fn_7100a7c484();
void fn_71009c5668();
void fn_71009b5aec();
extern char g_unk_7172750150[];
extern char g_unk_717273f070[];
extern char g_unk_717273d138[];
extern TypeConverter g_unk_7172750158;
extern TypeConverter g_unk_717273f078;
extern TypeConverter g_unk_717273d140;
extern TypeConverter g_unk_7172750178;
extern TypeConverter g_unk_717273f098;
extern TypeConverter g_unk_717273d160;
void fn_7100a7dbe4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71009c6714(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71009b6cf0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a7dbf0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71009c6720(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71009b6cfc(void* dst, const void* src) __attribute__((visibility("hidden")));

void fn_7100a7c630(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71009b5c38(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71009c5814(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void CElectricGeneratorComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172750198.ids);
    fn_7100a7bfc4();
    fn_710009ec00(g_unk_7172750030, g_unk_7172750198.field_0x20);
    InitEnum(&base::reflection::TypeObject<CElectricGeneratorComponent::EBlackOutZone, UnkEnumType>::object, "CElectricGeneratorComponent::EBlackOutZone", fn_7100a7c630, fn_7100a7c484,
             g_unk_7172750150, &g_unk_7172750158, fn_7100a7dbe4, &g_unk_7172750178, fn_7100a7dbf0);
}

void fn_71009b6e00() {
    InitHeaderIds(&g_unk_717273d180.ids);
    fn_71009b57c4();
    fn_710009ec00(g_unk_717273d018, g_unk_717273d180.field_0x20);
    InitEnum(&base::reflection::TypeObject<CSideEnemyMovement::EDir, UnkEnumType>::object, "CSideEnemyMovement::EDir", fn_71009b5c38, fn_71009b5aec,
             g_unk_717273d138, &g_unk_717273d140, fn_71009b6cf0, &g_unk_717273d160, fn_71009b6cfc);
}

void fn_71009c68e0() {
    InitHeaderIds(&g_unk_717273f0b8.ids);
    fn_71009c53f0();
    fn_710009ec00(g_unk_717273ef50, g_unk_717273f0b8.field_0x20);
    InitEnum(&base::reflection::TypeObject<CNavMeshItemStage::ESide, UnkEnumType>::object, "CNavMeshItemStage::ESide", fn_71009c5814, fn_71009c5668,
             g_unk_717273f070, &g_unk_717273f078, fn_71009c6714, &g_unk_717273f098, fn_71009c6720);
}

