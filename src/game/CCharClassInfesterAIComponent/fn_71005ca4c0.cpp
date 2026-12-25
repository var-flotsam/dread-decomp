// Static initialiser of the unit of the CCharClassInfesterAIComponent::ESubspecies enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71005ca4c0 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
extern UnkStatics_71005ca4c0 g_unk_71726ec2b8 __attribute__((visibility("hidden")));
namespace CCharClassInfesterAIComponent { enum class ESubspecies : s32; }
template <> UnkEnumType base::reflection::TypeObject<CCharClassInfesterAIComponent::ESubspecies, UnkEnumType>::object asm("g_type_CCharClassInfesterAIComponent_ESubspecies");
void fn_71005c9acc(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71005c9980();
extern char g_unk_71726ec268[];
extern TypeConverter g_unk_71726ec270;
extern TypeConverter g_unk_71726ec290;
void fn_71005ca3c4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71005ca3d0(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726ec2b0[];

void CCharClassInfesterAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726ec2b8.ids);
    InitEnum(&base::reflection::TypeObject<CCharClassInfesterAIComponent::ESubspecies, UnkEnumType>::object, "CCharClassInfesterAIComponent::ESubspecies", fn_71005c9acc, fn_71005c9980,
             g_unk_71726ec268, &g_unk_71726ec270, fn_71005ca3c4, &g_unk_71726ec290, fn_71005ca3d0);
    fn_71005c9c50();
    fn_710009ec00(g_unk_71726ec2b0, g_unk_71726ec2b8.field_0x20);
}
