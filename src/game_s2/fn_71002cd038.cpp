// Reset routine: state 1 releases the string id at +0x30 and notifies the target; states 1 and 2 clear the state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game_s2/UnkObject_71002ccae0.h"
#include "game_s2/UnkTarget.h"
#include "types.h"

struct UnkReset_2cd038;
void fn_71002cd038(UnkReset_2cd038* object) {
    auto* self = reinterpret_cast<UnkObject_71002ccae0*>(object);
    u32 state = self->field_0x50;
    if (state == 2) {
        self->field_0x50 = 0;
    } else if (state == 1) {
        self->field_0x30.~UnkStrIdTwoStep();
        if (self->field_0x8) {
            self->field_0x10 = 0;
            reinterpret_cast<void (*)(UnkTarget*, void*)>(self->field_0x28->vtable[9])(self->field_0x28, self->field_0x8);
            self->field_0x14 = 0;
        }
        self->field_0x50 = 0;
    }
}
