// Static initialiser of the unit of the CGoliathAttack::EGoliathAttackState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_710058f690 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    u8 field_0x38[8];
};
extern UnkStatics_710058f690 g_unk_71726e62c0 __attribute__((visibility("hidden")));
namespace CGoliathAttack { enum class EGoliathAttackState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CGoliathAttack::EGoliathAttackState, UnkEnumType>::object asm("g_unk_71726e6158");
void fn_710058df44(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_710058dd38();
extern char g_unk_71726e6270[];
extern TypeConverter g_unk_71726e6278;
extern TypeConverter g_unk_71726e6298;
void fn_710058f314(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710058f320(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726e62b8[];

void CGoliathAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726e62c0.ids);
    InitEnum(&base::reflection::TypeObject<CGoliathAttack::EGoliathAttackState, UnkEnumType>::object, "CGoliathAttack::EGoliathAttackState", fn_710058df44, fn_710058dd38,
             g_unk_71726e6270, &g_unk_71726e6278, fn_710058f314, &g_unk_71726e6298, fn_710058f320);
    fn_710058e0c8();
    fn_710009ec00(g_unk_71726e62b8, g_unk_71726e62c0.field_0x38);
    InitId(&g_unk_71726e62c0.field_0x20, "attack_init");
    InitId(&g_unk_71726e62c0.field_0x28, "attack_init_nearwall");
    InitId(&g_unk_71726e62c0.field_0x30, "floorshockwave");
}
