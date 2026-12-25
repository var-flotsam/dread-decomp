// Static initialiser of the unit of the CNailuggerAcidBallsAttack::EState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_7100625ba0 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    u8 field_0x28[8];
};
extern UnkStatics_7100625ba0 g_unk_71726f8550 __attribute__((visibility("hidden")));
extern char g_unk_71726f83e8[];
namespace CNailuggerAcidBallsAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CNailuggerAcidBallsAttack::EState, UnkEnumType>::object asm("g_unk_71726f83f0");
void fn_71006247ac(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006245a0();
extern char g_unk_71726f8508[];
extern TypeConverter g_unk_71726f8510;
extern TypeConverter g_unk_71726f8530;
void fn_7100625710(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710062571c(void* dst, const void* src) __attribute__((visibility("hidden")));

void CNailuggerAcidBallsAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726f8550.ids);
    fn_7100624324();
    fn_710009ec00(g_unk_71726f83e8, g_unk_71726f8550.field_0x28);
    InitEnum(&base::reflection::TypeObject<CNailuggerAcidBallsAttack::EState, UnkEnumType>::object, "CNailuggerAcidBallsAttack::EState", fn_71006247ac, fn_71006245a0,
             g_unk_71726f8508, &g_unk_71726f8510, fn_7100625710, &g_unk_71726f8530, fn_710062571c);
    InitId(&g_unk_71726f8550.field_0x20, "nailuggeracidball");
}
