// Static initialiser of the unit of the animtree::CAnimatedNodeDef::EAnimNodeType.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkStaticInitS7.h"
#include "../../../game_s7/UnkStatics_71002d4770.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"
#include "game/animtree/CAnimatedNodeDef.h"

using namespace unk_static_init;

extern UnkStatics_71002d4770 g_unk_71726a9100 __attribute__((visibility("hidden")));
extern char g_unk_71726a8f98[];
namespace animtree::CAnimatedNodeDef { enum class EAnimNodeType : s32; }
template <> UnkEnumType base::reflection::TypeObject<animtree::CAnimatedNodeDef::EAnimNodeType, UnkEnumType>::object asm("g_type_animtree_CAnimatedNodeDef_EAnimNodeType");
void fn_71002d3a24();
extern char g_unk_71726a90b8[];
extern TypeConverter g_unk_71726a90c0;
extern TypeConverter g_unk_71726a90e0;
void fn_71002d3ef4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71002d3f00(void* dst, const void* src) __attribute__((visibility("hidden")));

void CAnimatedNodeDef_InitStatics() {
    InitHeaderIds(&g_unk_71726a9100.ids);
    fn_71002d32f8();
    fn_710009ec00(g_unk_71726a8f98, g_unk_71726a9100.field_0x20);
    InitEnum(&base::reflection::TypeObject<animtree::CAnimatedNodeDef::EAnimNodeType, UnkEnumType>::object, "animtree::CAnimatedNodeDef::EAnimNodeType", fn_71002d3b70, fn_71002d3a24,
             g_unk_71726a90b8, &g_unk_71726a90c0, fn_71002d3ef4, &g_unk_71726a90e0, fn_71002d3f00);
}
