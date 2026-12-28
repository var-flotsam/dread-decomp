// Static initialiser of NailuggerAcidBallMovementComponent's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

struct UnkStatics_7100626e30 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    u8 pad_0x28[0x8];
    u8 field_0x30[8];
};
extern UnkStatics_7100626e30 g_unk_71726f8818 __attribute__((visibility("hidden")));
extern char g_unk_71726f8810[];

void CNailuggerAcidBallMovementComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726f8818.ids);
    InitClassId(&g_unk_71726f8818.field_0x18, "NailuggerAcidBallMovementComponent");
    InitId(&g_unk_71726f8818.field_0x20, "fDamageNailuggerSpit");
    fn_7100626184();
    fn_710009ec00(g_unk_71726f8810, g_unk_71726f8818.field_0x30);
}
