// Static initialiser of QuetzoaMultiTargetProjectileMovementComponent's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

struct UnkStatics_71006422e0 {
    HeaderIds ids;
    StrIdBase field_0x18;
    u8 pad_0x20[0x8];
    u8 field_0x28[8];
};
extern UnkStatics_71006422e0 g_unk_71726fae00 __attribute__((visibility("hidden")));
extern char g_unk_71726fadf8[];

void CQuetzoaMultiTargetProjectileMovementComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726fae00.ids);
    InitClassId(&g_unk_71726fae00.field_0x18, "QuetzoaMultiTargetProjectileMovementComponent");
    fn_71006411c4();
    fn_710009ec00(g_unk_71726fadf8, g_unk_71726fae00.field_0x28);
}
