// Static initialiser of a reflected component's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CGrapplePointComponent.h"

using namespace unk_static_init;

struct UnkStatics_71008232c0 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
extern UnkStatics_71008232c0 g_unk_7172723668 __attribute__((visibility("hidden")));
extern StrIdBase g_unk_71727235c8;
extern void* g_unk_7101a75830[];
void fn_71008230c8(UnkProperty* p);
void fn_7100821f40(void* p);
extern char g_unk_7172723620[];

void CGrapplePointComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172723668.ids);
    InitId(&g_unk_71727235c8, "GRAPPLE");
    InitProperty(&g_unk_71727235d0, g_unk_7101a75830, g_unk_71726db788, "Used", TypeOf<base::reflection::ValueType<bool>>(),
                 fn_71008230c8, fn_7100821f40);
    InitProperty(&g_unk_71727235f8, g_unk_7101a75830, g_unk_71726db788, "Position", TypeOf<base::reflection::ValueType<base::math::CVector3D>>(),
                 fn_71008230c8, fn_7100821f40);
    fn_7100821fbc();
    fn_710009ec00(g_unk_7172723620, g_unk_7172723668.field_0x20);
}
