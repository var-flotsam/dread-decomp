// Static initialiser of the unit of the CTakumakuDashAttack::EState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71006d0e30 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
extern UnkStatics_71006d0e30 g_unk_7172709448 __attribute__((visibility("hidden")));
extern char g_unk_71727092e0[];
namespace CTakumakuDashAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CTakumakuDashAttack::EState, UnkEnumType>::object asm("g_unk_71727092e8");
void fn_71006ce58c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006ce320();
extern char g_unk_7172709400[];
extern TypeConverter g_unk_7172709408;
extern TypeConverter g_unk_7172709428;
void fn_71006d0858(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006d0864(void* dst, const void* src) __attribute__((visibility("hidden")));

void CTakumakuDashAttack_InitStatics() {
    InitHeaderIds(&g_unk_7172709448.ids);
    fn_71006ce0a4();
    fn_710009ec00(g_unk_71727092e0, g_unk_7172709448.field_0x20);
    InitEnum(&base::reflection::TypeObject<CTakumakuDashAttack::EState, UnkEnumType>::object, "CTakumakuDashAttack::EState", fn_71006ce58c, fn_71006ce320,
             g_unk_7172709400, &g_unk_7172709408, fn_71006d0858, &g_unk_7172709428, fn_71006d0864);
}
