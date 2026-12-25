// Static initialiser of CKraidShockerSplashMovementComponent's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

struct UnkStatics_7100608040 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    u8 pad_0x30[0x8];
    u8 field_0x38[8];
};
extern UnkStatics_7100608040 g_unk_71726f4498 __attribute__((visibility("hidden")));
extern char g_unk_71726f4490[];

void CKraidShockerSplashMovementComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726f4498.ids);
    InitId(&g_unk_71726f4498.field_0x18, "floorshockwave");
    InitId(&g_unk_71726f4498.field_0x20, "fDamageKraidShockerSplash");
    InitClassId(&g_unk_71726f4498.field_0x28, "CKraidShockerSplashMovementComponent");
    fn_7100606dbc();
    fn_710009ec00(g_unk_71726f4490, g_unk_71726f4498.field_0x38);
}
