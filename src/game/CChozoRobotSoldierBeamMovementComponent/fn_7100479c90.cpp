// Static initialiser of the unit of the reflected types.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

struct UnkStatics_7100479c90 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    u8 pad_0x40[0x8];
    u8 field_0x48[8];
};
extern UnkStatics_7100479c90 g_unk_71726cd548 __attribute__((visibility("hidden")));
extern char g_unk_71726cd540[];

void CChozoRobotSoldierBeamMovementComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726cd548.ids);
    InitClassId(&g_unk_71726cd548.field_0x18, "ChozoRobotSoldierBeamMovementComponent");
    InitId(&g_unk_71726cd548.field_0x20, "fDamageChozoRobotSoldierCannonShot");
    InitId(&g_unk_71726cd548.field_0x28, "fDamageChozoRobotSoldierCannonShotCharged");
    InitId(&g_unk_71726cd548.field_0x30, "fDamageChozoRobotSoldierCannonShotElite");
    InitId(&g_unk_71726cd548.field_0x38, "fDamageChozoRobotSoldierCannonShotChargedElite");
    fn_7100478eb4();
    fn_710009ec00(g_unk_71726cd540, g_unk_71726cd548.field_0x48);
}
