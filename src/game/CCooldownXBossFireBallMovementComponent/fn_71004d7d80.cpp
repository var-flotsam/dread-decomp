// Static initialiser of the unit of the reflected types.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "../../game_s7/UnkStatics_71004d7d80.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

extern UnkStatics_71004d7d80 g_unk_71726d8c58 __attribute__((visibility("hidden")));
extern char g_unk_71726d8c50[];

void CCooldownXBossFireBallMovementComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726d8c58.ids);
    InitClassId(&g_unk_71726d8c58.field_0x18, "CooldownXBossFireBallMovementComponent");
    InitId(&g_unk_71726d8c58.field_0x20, "fDamageCooldownXBossFireBall");
    fn_71004d70d4();
    fn_710009ec00(g_unk_71726d8c50, g_unk_71726d8c58.field_0x30);
}
