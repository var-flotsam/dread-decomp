// Static initialiser of the unit of the CCharClassQuetzoaAIComponent::ESubspecies enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_7100649430 {
    HeaderIds ids;
    u8 pad_0x18[0x10];
    u8 field_0x28[8];
    u8 pad_0x30[0x130];
    u8 field_0x160[8];
};
extern UnkStatics_7100649430 g_unk_71726fbd88 __attribute__((visibility("hidden")));
extern char g_unk_71726fbbe8[];
extern UnkTunable g_tunable_char_class_quetzoa_ai_component;
extern void* g_unk_7101a5a210[];
namespace CCharClassQuetzoaAIComponent { enum class ESubspecies : s32; }
template <> UnkEnumType base::reflection::TypeObject<CCharClassQuetzoaAIComponent::ESubspecies, UnkEnumType>::object asm("g_type_CCharClassQuetzoaAIComponent_ESubspecies");
void fn_7100648b5c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100648a10();
extern char g_unk_71726fbd38[];
extern TypeConverter g_unk_71726fbd40;
extern TypeConverter g_unk_71726fbd60;
void fn_7100649274(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100649280(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726fbd80[];

void CCharClassQuetzoaAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726fbd88.ids);
    fn_71006483b4();
    fn_710009ec00(g_unk_71726fbbe8, g_unk_71726fbd88.field_0x28);
    InitTunable(&g_tunable_char_class_quetzoa_ai_component, fn_7100136ecc, g_unk_7101a5a210, fn_7100075104);
    InitEnum(&base::reflection::TypeObject<CCharClassQuetzoaAIComponent::ESubspecies, UnkEnumType>::object, "CCharClassQuetzoaAIComponent::ESubspecies", fn_7100648b5c, fn_7100648a10,
             g_unk_71726fbd38, &g_unk_71726fbd40, fn_7100649274, &g_unk_71726fbd60, fn_7100649280);
    fn_7100648ce0();
    fn_710009ec00(g_unk_71726fbd80, g_unk_71726fbd88.field_0x160);
}
