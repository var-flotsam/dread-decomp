// Static initialiser of the unit of the CCharClassSabotoruAIComponent::ESubspecies enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_7100677670 {
    HeaderIds ids;
    u8 pad_0x18[0x10];
    u8 field_0x28[8];
    u8 pad_0x30[0x130];
    u8 field_0x160[8];
};
extern UnkStatics_7100677670 g_unk_7172700860 __attribute__((visibility("hidden")));
namespace CCharClassSabotoruAIComponent { enum class ESubspecies : s32; }
template <> UnkEnumType base::reflection::TypeObject<CCharClassSabotoruAIComponent::ESubspecies, UnkEnumType>::object asm("g_type_CCharClassSabotoruAIComponent_ESubspecies");
void fn_710067664c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100676500();
extern char g_unk_71727007d8[];
extern TypeConverter g_unk_71727007e0;
extern TypeConverter g_unk_7172700800;
void fn_7100677498(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006774a4(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_7172700820[];
extern char g_unk_7172700821[];
extern UnkTunable g_tunable_char_class_sabotoru_ai_component;
extern void* g_unk_7101a5e950[];

void CCharClassSabotoruAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172700860.ids);
    InitEnum(&base::reflection::TypeObject<CCharClassSabotoruAIComponent::ESubspecies, UnkEnumType>::object, "CCharClassSabotoruAIComponent::ESubspecies", fn_710067664c, fn_7100676500,
             g_unk_71727007d8, &g_unk_71727007e0, fn_7100677498, &g_unk_7172700800, fn_71006774a4);
    fn_71006767d0();
    fn_710009ec00(g_unk_7172700820, g_unk_7172700860.field_0x28);
    fn_7100676c10();
    fn_710009ec00(g_unk_7172700821, g_unk_7172700860.field_0x160);
    InitTunable(&g_tunable_char_class_sabotoru_ai_component, fn_7100136ecc, g_unk_7101a5e950, fn_7100075104);
}
