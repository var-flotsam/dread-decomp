// Static initialiser of NailuggerAcidBallMovementComponent's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStatics_71004d7d80.h"
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

extern UnkStatics_71004d7d80 g_unk_71726f8818 __attribute__((visibility("hidden")));
extern char g_unk_71726f8810[];

void CNailuggerAcidBallMovementComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726f8818.ids);
    InitClassId(&g_unk_71726f8818.field_0x18, "NailuggerAcidBallMovementComponent");
    InitId(&g_unk_71726f8818.field_0x20, "fDamageNailuggerSpit");
    fn_7100626184();
    fn_710009ec00(g_unk_71726f8810, g_unk_71726f8818.field_0x30);
}
