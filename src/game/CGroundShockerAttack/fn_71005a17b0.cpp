// Static initialiser of the unit of the CGroundShockerAttack::EState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71005a17b0 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    u8 field_0x30[8];
};
extern UnkStatics_71005a17b0 g_unk_71726e8028 __attribute__((visibility("hidden")));
extern char g_unk_71726e7ec0[];
namespace CGroundShockerAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CGroundShockerAttack::EState, UnkEnumType>::object asm("g_unk_71726e7ec8");
void fn_71005a0814(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71005a0488();
extern char g_unk_71726e7fe0[];
extern TypeConverter g_unk_71726e7fe8;
extern TypeConverter g_unk_71726e8008;
void fn_71005a1250(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71005a125c(void* dst, const void* src) __attribute__((visibility("hidden")));

void CGroundShockerAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726e8028.ids);
    fn_71005a020c();
    fn_710009ec00(g_unk_71726e7ec0, g_unk_71726e8028.field_0x30);
    InitEnum(&base::reflection::TypeObject<CGroundShockerAttack::EState, UnkEnumType>::object, "CGroundShockerAttack::EState", fn_71005a0814, fn_71005a0488,
             g_unk_71726e7fe0, &g_unk_71726e7fe8, fn_71005a1250, &g_unk_71726e8008, fn_71005a125c);
    InitId(&g_unk_71726e8028.field_0x20, "attack_hit_init");
    InitId(&g_unk_71726e8028.field_0x28, "attack_hit_end");
}
