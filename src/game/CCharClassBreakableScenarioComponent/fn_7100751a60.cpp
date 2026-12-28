// Static initialiser of CBreakableScenarioComponent's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CNavMeshItemComponent.h"

using namespace unk_static_init;

struct UnkStatics_7100751a60 {
    HeaderIds ids;
    u8 pad_0x18[0x10];
    StrIdBase field_0x28;
    u8 field_0x30[8];
    u8 pad_0x38[0x130];
    u8 field_0x168[8];
};
extern UnkStatics_7100751a60 g_unk_71727110f0 __attribute__((visibility("hidden")));
extern UnkPropertyEx<> g_unk_7172711098;
extern char g_unk_71727110d8[];
extern char g_unk_71727110d9[];

void fn_7100751a60() {
    InitHeaderIds(&g_unk_71727110f0.ids);
    InitPropertyEx(&g_unk_7172711098, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "BREAKABLE_OCCLUDERS", &g_unk_717273e7f0,
                  fn_71004fd2cc, fn_71004fa3b8);
    fn_7100750d48();
    fn_710009ec00(g_unk_71727110d8, g_unk_71727110f0.field_0x30);
    fn_7100751108();
    fn_710009ec00(g_unk_71727110d9, g_unk_71727110f0.field_0x168);
    InitClassId(&g_unk_71727110f0.field_0x28, "CBreakableScenarioComponent");
}
