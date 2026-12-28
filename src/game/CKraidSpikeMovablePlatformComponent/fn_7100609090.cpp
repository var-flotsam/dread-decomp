// Static initialiser of CKraidSpikeMovablePlatformComponent's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

struct UnkStatics_7100609090 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    u8 pad_0x28[0x8];
    u8 field_0x30[8];
};
extern UnkStatics_7100609090 g_unk_71726f4610 __attribute__((visibility("hidden")));
extern char g_unk_71726f4608[];

void CKraidSpikeMovablePlatformComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726f4610.ids);
    InitId(&g_unk_71726f4610.field_0x18, "fDamageKraidSpikes");
    InitClassId(&g_unk_71726f4610.field_0x20, "CKraidSpikeMovablePlatformComponent");
    fn_71006081c4();
    fn_710009ec00(g_unk_71726f4608, g_unk_71726f4610.field_0x30);
}
