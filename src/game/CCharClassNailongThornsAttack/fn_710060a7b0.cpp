// Static initialiser of the unit of the CCharClassNailongThornsAttack::EDepthornAttackType enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_710060a7b0 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
extern UnkStatics_710060a7b0 g_unk_71726f4a48 __attribute__((visibility("hidden")));
namespace CCharClassNailongThornsAttack { enum class EDepthornAttackType : s32; }
template <> UnkEnumType base::reflection::TypeObject<CCharClassNailongThornsAttack::EDepthornAttackType, UnkEnumType>::object asm("g_type_CCharClassNailongThornsAttack_EDepthornAttackType");
void fn_71006098b4(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100609708();
extern char g_unk_71726f49f8[];
extern TypeConverter g_unk_71726f4a00;
extern TypeConverter g_unk_71726f4a20;
void fn_710060a6e4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710060a6f0(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726f4a40[];

void CCharClassNailongThornsAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726f4a48.ids);
    InitEnum(&base::reflection::TypeObject<CCharClassNailongThornsAttack::EDepthornAttackType, UnkEnumType>::object, "CCharClassNailongThornsAttack::EDepthornAttackType", fn_71006098b4, fn_7100609708,
             g_unk_71726f49f8, &g_unk_71726f4a00, fn_710060a6e4, &g_unk_71726f4a20, fn_710060a6f0);
    fn_7100609a38();
    fn_710009ec00(g_unk_71726f4a40, g_unk_71726f4a48.field_0x20);
}
