// Static initialiser of the unit of the CCharClassTakumakuAIComponent::ESubspecies enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71006d39c0 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    u8 field_0x28[8];
};
extern UnkStatics_71006d39c0 g_unk_71727099c8 __attribute__((visibility("hidden")));
extern char g_unk_7172709860[];
namespace CCharClassTakumakuAIComponent { enum class ESubspecies : s32; }
template <> UnkEnumType base::reflection::TypeObject<CCharClassTakumakuAIComponent::ESubspecies, UnkEnumType>::object asm("g_type_CCharClassTakumakuAIComponent_ESubspecies");
void fn_71006d3360(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006d31b4();
extern char g_unk_7172709980[];
extern TypeConverter g_unk_7172709988;
extern TypeConverter g_unk_71727099a8;
void fn_71006d3864(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006d3870(void* dst, const void* src) __attribute__((visibility("hidden")));

void CCharClassTakumakuAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_71727099c8.ids);
    fn_71006d2174();
    fn_710009ec00(g_unk_7172709860, g_unk_71727099c8.field_0x28);
    InitEnum(&base::reflection::TypeObject<CCharClassTakumakuAIComponent::ESubspecies, UnkEnumType>::object, "CCharClassTakumakuAIComponent::ESubspecies", fn_71006d3360, fn_71006d31b4,
             g_unk_7172709980, &g_unk_7172709988, fn_71006d3864, &g_unk_71727099a8, fn_71006d3870);
    InitId(&g_unk_71727099c8.field_0x20, "turn_relax");
}
