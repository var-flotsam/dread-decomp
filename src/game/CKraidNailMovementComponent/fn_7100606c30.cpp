// Static initialiser of CKraidNailMovementComponent's unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"

using namespace unk_static_init;

struct UnkStatics_7100606c30 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    u8 pad_0x30[0x8];
    u8 field_0x38[8];
};
extern UnkStatics_7100606c30 g_unk_71726f4320 __attribute__((visibility("hidden")));
extern char g_unk_71726f4318[];

void CKraidNailMovementComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726f4320.ids);
    InitId(&g_unk_71726f4320.field_0x18, "fDamageKraidSpinningNails");
    InitClassId(&g_unk_71726f4320.field_0x20, "CKraidNailMovementComponent");
    InitId(&g_unk_71726f4320.field_0x28, "kraid");
    fn_7100606184();
    fn_710009ec00(g_unk_71726f4318, g_unk_71726f4320.field_0x38);
}
