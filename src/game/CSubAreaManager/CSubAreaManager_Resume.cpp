// CSubAreaManager unit: in state 1 (+0x110), when the current sub-area (+0x3f0) asks for it through
// its flag at +0x181 or the mode at +0x108 is already 1, clears +0x10c and runs fn_7100ee62bc on it,
// keeping the mode unchanged. Names and layouts are placeholders (the full ones are in
// src/game/CSubAreaManager.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU2577.h"
#include "types.h"
struct CSubAreaManager;
struct UnkSubArea;
struct UnkSubAreaView {
    u8 pad_0x0[0x181];
    bool field_0x181;
};
void fn_7100eeb834(UnkSubAreaMgr_b190* self) {
    UnkSubAreaView* cur = reinterpret_cast<UnkSubAreaView*>(self->field_0x3f0);
    u32 old = self->field_0x108;
    if (cur->field_0x181)
        self->field_0x108 = 1;
    if (self->field_0x110 == 1 && self->field_0x108 == 1) {
        self->field_0x10c = 0;
        if (cur->field_0x181)
            self->field_0x108 = old;
        fn_7100ee62bc(reinterpret_cast<CSubAreaManager*>(self), reinterpret_cast<UnkSubArea*>(cur));
    }
}
