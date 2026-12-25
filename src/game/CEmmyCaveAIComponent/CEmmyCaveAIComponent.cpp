// A constructor in the CEmmyCaveAIComponent unit: the base constructor fn_710053e5c0, the vtable,
// a cleared word at +0x2a6f8, the list at +0x2a700 (fn_71004f112c), then the post-construction
// virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CEmmyCaveAIComponent.h"
#include "game/UnkTU811.h"
#include "types.h"

// Declared as src/game/CEmmyProtoAIComponent/fn_71004faad4.cpp does.
struct UnkComponent_71004faad4;
void fn_71004f112c(void* self);

struct UnkEmmyCaveDef {
    void** vtable;
    u8 pad_0x8[0x2a6f0];
    u64 field_0x2a6f8;
    u8 field_0x2a700[0x30];
};

void fn_71004f14c0(UnkEmmyCaveDef* self) {
    fn_710053e5c0(reinterpret_cast<UnkComponent_71004faad4*>(self));
    self->vtable = g_unk_7101a43038 + 2;
    self->field_0x2a6f8 = 0;
    fn_71004f112c(self->field_0x2a700);
    reinterpret_cast<void (*)(UnkEmmyCaveDef*)>(self->vtable[3])(self);
}
