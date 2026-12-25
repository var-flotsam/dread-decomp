// Static initialiser of the unit of the EShellState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71006bcc90 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    StrIdBase field_0x40;
    StrIdBase field_0x48;
    StrIdBase field_0x50;
    u8 pad_0x58[0x8];
    u8 field_0x60[8];
};
extern UnkStatics_71006bcc90 g_unk_7172707188 __attribute__((visibility("hidden")));
enum class EShellState : s32;
template <> UnkEnumType base::reflection::TypeObject<EShellState, UnkEnumType>::object asm("g_type_EShellState");
void fn_71006b973c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006b95f0();
extern char g_unk_7172707138[];
extern TypeConverter g_unk_7172707140;
extern TypeConverter g_unk_7172707160;
void fn_71006bca54(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006bca60(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_7172707180[];

void CShelmitAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172707188.ids);
    InitId(&g_unk_7172707188.field_0x18, "Angle");
    InitId(&g_unk_7172707188.field_0x20, "Factor");
    InitId(&g_unk_7172707188.field_0x28, "unsheltered_relax");
    InitId(&g_unk_7172707188.field_0x30, "fDamageShelmitExplosion");
    InitId(&g_unk_7172707188.field_0x38, "fDamageShelmitDefault");
    InitId(&g_unk_7172707188.field_0x40, "fDamageShelmitNakedExplosion");
    InitId(&g_unk_7172707188.field_0x48, "fDamageShelmitNakedDefault");
    InitId(&g_unk_7172707188.field_0x50, "flee2patrol_walk");
    InitEnum(&base::reflection::TypeObject<EShellState, UnkEnumType>::object, "EShellState", fn_71006b973c, fn_71006b95f0,
             g_unk_7172707138, &g_unk_7172707140, fn_71006bca54, &g_unk_7172707160, fn_71006bca60);
    fn_71006b98c0();
    fn_710009ec00(g_unk_7172707180, g_unk_7172707188.field_0x60);
}
