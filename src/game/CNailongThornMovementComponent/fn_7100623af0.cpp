// Static initialiser of NailongThornMovementComponent's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

struct UnkStatics_7100623af0 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    u8 pad_0x30[0x8];
    u8 field_0x38[8];
};
extern UnkStatics_7100623af0 g_unk_71726f8118 __attribute__((visibility("hidden")));
extern char g_unk_71726f8100[];

void CNailongThornMovementComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726f8118.ids);
    InitClassId(&g_unk_71726f8118.field_0x18, "NailongThornMovementComponent");
    InitId(&g_unk_71726f8118.field_0x20, "fDamageNailongThorn");
    InitId(&g_unk_71726f8118.field_0x28, "fDamageDepthornBall");
    fn_7100622d34();
    fn_710009ec00(g_unk_71726f8100, g_unk_71726f8118.field_0x38);
}
