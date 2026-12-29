// Static initialiser of CKraidAcidBlobsMovementComponent's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "../../game_s7/UnkStatics_71004d7d80.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

extern UnkStatics_71004d7d80 g_unk_71726f4048 __attribute__((visibility("hidden")));
extern char g_unk_71726f4040[];

void CKraidAcidBlobsMovementComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726f4048.ids);
    InitClassId(&g_unk_71726f4048.field_0x18, "CKraidAcidBlobsMovementComponent");
    InitId(&g_unk_71726f4048.field_0x20, "fDamageKraidAcidBlobs");
    fn_71006043e4();
    fn_710009ec00(g_unk_71726f4040, g_unk_71726f4048.field_0x30);
}
