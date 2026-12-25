// Static initialiser of the unit of the CCharClassHecathonAIComponent::ESubspecies enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassHecathonAIComponent.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71005a7870 {
    HeaderIds ids;
    u8 pad_0x18[0x10];
    u8 field_0x28[8];
    u8 pad_0x30[0x130];
    u8 field_0x160[8];
};
extern UnkStatics_71005a7870 g_unk_71726e8d70 __attribute__((visibility("hidden")));
namespace CCharClassHecathonAIComponent { enum class ESubspecies : s32; }
template <> UnkEnumType base::reflection::TypeObject<CCharClassHecathonAIComponent::ESubspecies, UnkEnumType>::object asm("g_type_CCharClassHecathonAIComponent_ESubspecies");
void fn_71005a610c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71005a5fc0();
extern char g_unk_71726e8cb0[];
extern TypeConverter g_unk_71726e8cb8;
extern TypeConverter g_unk_71726e8cd8;
void fn_71005a7694(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71005a76a0(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726e8cf8[];
extern char g_unk_71726e8cf9[];
extern void* g_unk_7101a4f768[];

void CCharClassHecathonAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726e8d70.ids);
    InitEnum(&base::reflection::TypeObject<CCharClassHecathonAIComponent::ESubspecies, UnkEnumType>::object, "CCharClassHecathonAIComponent::ESubspecies", fn_71005a610c, fn_71005a5fc0,
             g_unk_71726e8cb0, &g_unk_71726e8cb8, fn_71005a7694, &g_unk_71726e8cd8, fn_71005a76a0);
    fn_71005a6290();
    fn_710009ec00(g_unk_71726e8cf8, g_unk_71726e8d70.field_0x28);
    fn_71005a65bc();
    fn_710009ec00(g_unk_71726e8cf9, g_unk_71726e8d70.field_0x160);
    InitTunable(&g_tunable_char_class_hecatho_ai_component, fn_7100136ecc, g_unk_7101a4f768, fn_7100075104);
}
