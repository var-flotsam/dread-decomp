// Static initialiser of the unit of the CShelmitPlasmaRayAttack::EAttackState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71006b6e50 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    UnkFilePathStrIdBase field_0x28;
    UnkFilePathStrIdBase field_0x30;
    UnkFilePathStrIdBase field_0x38;
    u8 pad_0x40[0x8];
    u8 field_0x48[8];
};
extern UnkStatics_71006b6e50 g_unk_7172706920 __attribute__((visibility("hidden")));
extern char g_unk_71727067b8[];
namespace CShelmitPlasmaRayAttack { enum class EAttackState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CShelmitPlasmaRayAttack::EAttackState, UnkEnumType>::object asm("g_unk_71727067c0");
void fn_71006b36bc(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006b31b0();
extern char g_unk_71727068d8[];
extern TypeConverter g_unk_71727068e0;
extern TypeConverter g_unk_7172706900;
void fn_71006b67c8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006b67d4(void* dst, const void* src) __attribute__((visibility("hidden")));

void CShelmitPlasmaRayAttack_InitStatics() {
    InitHeaderIds(&g_unk_7172706920.ids);
    InitId(&g_unk_7172706920.field_0x18, "plasma_ray");
    InitId(&g_unk_7172706920.field_0x20, "Angle");
    InitPathId(&g_unk_7172706920.field_0x28, "actors/characters/shelmit/fx/shelmitimpactground.bcptl");
    InitPathId(&g_unk_7172706920.field_0x30, "actors/characters/shelmit/fx/shelmitimpactloop.bcptl");
    InitPathId(&g_unk_7172706920.field_0x38, "actors/characters/shelmit/fx/shelmit_destructionpath.bcptl");
    fn_71006b2f34();
    fn_710009ec00(g_unk_71727067b8, g_unk_7172706920.field_0x48);
    InitEnum(&base::reflection::TypeObject<CShelmitPlasmaRayAttack::EAttackState, UnkEnumType>::object, "CShelmitPlasmaRayAttack::EAttackState", fn_71006b36bc, fn_71006b31b0,
             g_unk_71727068d8, &g_unk_71727068e0, fn_71006b67c8, &g_unk_7172706900, fn_71006b67d4);
}
