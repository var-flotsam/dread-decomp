// Static initialiser of the unit of the CInfesterShootAttack::EState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71005c7830 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    u8 field_0x38[8];
};
extern UnkStatics_71005c7830 g_unk_71726ebbc0 __attribute__((visibility("hidden")));
extern char g_unk_71726eba58[];
namespace CInfesterShootAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CInfesterShootAttack::EState, UnkEnumType>::object asm("g_unk_71726eba60");
void fn_71005c6204(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71005c6058();
extern char g_unk_71726ebb78[];
extern TypeConverter g_unk_71726ebb80;
extern TypeConverter g_unk_71726ebba0;
void fn_71005c73a8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71005c73b4(void* dst, const void* src) __attribute__((visibility("hidden")));

void CInfesterShootAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726ebbc0.ids);
    fn_71005c5ddc();
    fn_710009ec00(g_unk_71726eba58, g_unk_71726ebbc0.field_0x38);
    InitEnum(&base::reflection::TypeObject<CInfesterShootAttack::EState, UnkEnumType>::object, "CInfesterShootAttack::EState", fn_71005c6204, fn_71005c6058,
             g_unk_71726ebb78, &g_unk_71726ebb80, fn_71005c73a8, &g_unk_71726ebba0, fn_71005c73b4);
    InitId(&g_unk_71726ebbc0.field_0x20, "shoot");
    InitId(&g_unk_71726ebbc0.field_0x28, "turn_shoot");
    InitId(&g_unk_71726ebbc0.field_0x30, "relax");
}
