// Static initialiser of the unit of CEmmyCaveAIComponent: a string id, a property and the class
// registration.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CEmmyCaveAIComponent.h"

using namespace unk_static_init;

struct UnkStatics_71004f1820 {
    HeaderIds ids;
    u8 pad_0x18[8];
    u8 field_0x20[8];
};
extern UnkStatics_71004f1820 g_unk_71726db7c0 __attribute__((visibility("hidden")));
extern StrIdBase g_unk_71726db740;
extern void* g_unk_7101a438b8[];
void fn_71004f0038(void* p);
extern char g_unk_71726db770[];

void CEmmyCaveAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726db7c0.ids);
    InitId(&g_unk_71726db740, "EMMY_CAVE");
    InitProperty(&g_unk_71726db748, g_unk_7101a438b8, g_unk_71726db788, "ForceGrab2", TypeOf<base::reflection::ValueType<bool>>(),
                 fn_71004f1338, fn_71004f0038);
    fn_71004f00b4();
    fn_710009ec00(g_unk_71726db770, g_unk_71726db7c0.field_0x20);
}
