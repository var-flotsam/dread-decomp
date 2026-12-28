// A constructor in the CCharClassShipRechargeComponent unit: the base constructor fn_7100a7b494, the
// vtable, two strings set up at +0x1b8 and +0x1e8 (fn_710007e6c4), then the post-construction virtual
// call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassUsableComponent.h"
#include "game/UnkTU57.h"
#include "types.h"

struct UnkShipRechargeDef {
    void** vtable;
    u8 pad_0x8[0x1b0];
    u8 sSaveUseSuccessMessage[0x30];
    u8 sSaveUseQuestionID[0x30];
};

extern void* g_unk_7101a926f0[];

void fn_7100a8b37c(UnkShipRechargeDef* self) {
    fn_7100a7b494(self);
    self->vtable = &g_unk_7101a926f0[2];
    fn_710007e6c4(self->sSaveUseSuccessMessage);
    fn_710007e6c4(self->sSaveUseQuestionID);
    reinterpret_cast<void (*)(UnkShipRechargeDef*)>(self->vtable[3])(self);
}
