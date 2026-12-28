// Static initialiser of the unit of the CSabotoruTurnInDoorAttack::EState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71006741d0 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    u8 field_0x28[8];
};
extern UnkStatics_71006741d0 g_unk_71726fffe0 __attribute__((visibility("hidden")));
extern char g_unk_71726ffe78[];
namespace CSabotoruTurnInDoorAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CSabotoruTurnInDoorAttack::EState, UnkEnumType>::object asm("g_unk_71726ffe80");
void fn_710067307c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100672e10();
extern char g_unk_71726fff98[];
extern TypeConverter g_unk_71726fffa0;
extern TypeConverter g_unk_71726fffc0;
void fn_7100673d40(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100673d4c(void* dst, const void* src) __attribute__((visibility("hidden")));

void CSabotoruTurnInDoorAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726fffe0.ids);
    fn_7100672b94();
    fn_710009ec00(g_unk_71726ffe78, g_unk_71726fffe0.field_0x28);
    InitEnum(&base::reflection::TypeObject<CSabotoruTurnInDoorAttack::EState, UnkEnumType>::object, "CSabotoruTurnInDoorAttack::EState", fn_710067307c, fn_7100672e10,
             g_unk_71726fff98, &g_unk_71726fffa0, fn_7100673d40, &g_unk_71726fffc0, fn_7100673d4c);
    InitId(&g_unk_71726fffe0.field_0x20, "initattack");
}
