// Static initialiser of the unit of the CCentralUnitCannonAIComponent::EState.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71003fe930 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    u8 pad_0x30[0x50];
    u8 field_0x80[8];
};
extern UnkStatics_71003fe930 g_unk_71726c30e0 __attribute__((visibility("hidden")));
extern char g_unk_71726c2f78[];
namespace CCentralUnitCannonAIComponent { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CCentralUnitCannonAIComponent::EState, UnkEnumType>::object asm("g_unk_71726c2f80");
void fn_71003fb528(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71003fb1fc();
extern char g_unk_71726c3098[];
extern TypeConverter g_unk_71726c30a0;
extern TypeConverter g_unk_71726c30c0;
void fn_71003fe278(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71003fe284(void* dst, const void* src) __attribute__((visibility("hidden")));

void CCentralUnitCannonAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726c30e0.ids);
    fn_71003fafa0();
    fn_710009ec00(g_unk_71726c2f78, g_unk_71726c30e0.field_0x80);
    InitEnum(&base::reflection::TypeObject<CCentralUnitCannonAIComponent::EState, UnkEnumType>::object, "CCentralUnitCannonAIComponent::EState", fn_71003fb528, fn_71003fb1fc,
             g_unk_71726c3098, &g_unk_71726c30a0, fn_71003fe278, &g_unk_71726c30c0, fn_71003fe284);
    InitId(&g_unk_71726c30e0.field_0x20, "cannon");
    InitId(&g_unk_71726c30e0.field_0x28, "cucannonbeam");
}
