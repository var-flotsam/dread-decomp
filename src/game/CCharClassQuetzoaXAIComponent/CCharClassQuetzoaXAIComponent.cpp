// A constructor in the CCharClassQuetzoaXAIComponent unit: the CCharClassQuetzoaAIComponent
// constructor fn_71006490e8, the vtable, the member at +0x710 (fn_710063d208), the float at +0x4e0
// (1.2), two cleared flags, then the post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBossAIComponent.h"
#include "types.h"

void CCharClassQuetzoaAIComponent_ConstructBase(void* self);
void fn_710063d208(void* self);
extern void* g_unk_7101a58e88[];

struct UnkQuetzoaXDef : UnkBossAIComponent {
    u8 pad_0x528[0x1e8];
    u8 field_0x710[0x10];
};

void fn_710063eedc(UnkQuetzoaXDef* self) {
    CCharClassQuetzoaAIComponent_ConstructBase(self);
    self->vtable = g_unk_7101a58e88 + 2;
    fn_710063d208(self->field_0x710);
    self->field_0x4e0 = 1.2f;
    self->field_0x409 = 0;
    self->field_0x50c = 0;
    reinterpret_cast<void (*)(UnkQuetzoaXDef*)>(self->vtable[3])(self);
}
