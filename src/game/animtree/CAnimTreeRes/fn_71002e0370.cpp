// Static initialiser of the unit of animtree::CAnimTreeRes: the header ids, three function-holding
// statics, the class registration and a resource type registered under "animtree".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkFnObj.h"
#include "game/UnkTUInit.h"
#include "game/animtree/CAnimTreeRes.h"

using namespace unk_static_init;

struct UnkStatics_71002e0370 {
    HeaderIds ids;
    u8 pad_0x18[8];
    UnkFnObj field_0x20;
    UnkFnObj field_0x50;
    UnkFnObj field_0x80;
    u8 field_0xb0[8];
};
extern UnkStatics_71002e0370 g_unk_71726aadc8 __attribute__((visibility("hidden")));
extern char g_unk_71726aad40[];

void CAnimTreeRes_InitStatics() {
    InitHeaderIds(&g_unk_71726aadc8.ids);
    g_unk_71726aadc8.field_0x20 = {{0, 0, 0}, fn_710000cf00, {0, 0}};
    g_unk_71726aadc8.field_0x50 = {{0, 0, 0}, fn_710000d470, {0, 0}};
    g_unk_71726aadc8.field_0x80 = {{0, 0, 0}, fn_710000d4f4, {0, 0}};
    fn_71002dfda8();
    fn_710009ec00(g_unk_71726aad40, g_unk_71726aadc8.field_0xb0);
    [] {
        UnkResFormat types[1];
        const char* sources0[1];
        sources0[0] = ".msat";
        fn_7100004578(&types[0], "animtree::CAnimTreeRes", ".bmsat", sources0, 1);
        fn_7100004698(g_unk_71726aad48, "animtree", types, 1);
        fn_7100004a44(&types[0]);
    }();
    __cxa_atexit(fn_7100004b94, g_unk_71726aad48, g_unk_7101a19000);
}
