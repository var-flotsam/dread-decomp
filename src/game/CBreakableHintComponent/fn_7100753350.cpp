// Static initialiser of a reflected component's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBreakableHintComponent.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CLogicShapeComponent.h"

using namespace unk_static_init;

struct UnkStatics_7100753350 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
extern UnkStatics_7100753350 g_unk_71727113d8 __attribute__((visibility("hidden")));
extern char g_unk_71727113d0[];

void CBreakableHintComponent_InitStatics() {
    InitHeaderIds(&g_unk_71727113d8.ids);
    InitPropertyEx(&g_unk_7172711390, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "BREAKABLE_HINTS", &g_unk_7172735f58,
                  fn_71004fd2cc, fn_71004fa3b8);
    fn_7100751c60();
    fn_710009ec00(g_unk_71727113d0, g_unk_71727113d8.field_0x20);
}
