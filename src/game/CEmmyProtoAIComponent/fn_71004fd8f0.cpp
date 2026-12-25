// Static initialiser of the unit of CEmmyProtoAIComponent: its string ids, a property and the
// class registration.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CEmmyProtoAIComponent.h"

using namespace unk_static_init;

struct UnkStatics_71004fd8f0 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    u8 pad_0x40[0x90];
    u8 field_0xd0[8];
};
extern UnkStatics_71004fd8f0 g_unk_71726dd1e0 __attribute__((visibility("hidden")));
extern char g_unk_71726dd198[];

void CEmmyProtoAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726dd1e0.ids);
    InitId(&g_unk_71726dd1e0.field_0x18, "floorslide");
    InitId(&g_unk_71726dd1e0.field_0x20, "protoemmyai");
    InitId(&g_unk_71726dd1e0.field_0x28, "Stretched");
    InitId(&g_unk_71726dd1e0.field_0x30, "EmmyProtoAIComponent");
    InitId(&g_unk_71726dd1e0.field_0x38, "EmmyProtoAIComponent");
    InitPropertyEx(&g_unk_71726dd158, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc,
                  "EMMY_PROTO_GRAB_TUTO_LAUNCHED", TypeOf<base::reflection::ValueType<bool>>(), fn_71004fd2cc, fn_71004fa3b8);
    fn_71004fa488();
    fn_710009ec00(g_unk_71726dd198, g_unk_71726dd1e0.field_0xd0);
}
