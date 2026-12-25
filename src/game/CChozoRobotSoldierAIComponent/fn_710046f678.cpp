// Node routine that calls fn_71003ace0c and initialises or clears fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CBossAIComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_710046f678 {
    u8 pad_0x0[0x15a0];
    u64 field_0x15a0;
    u64 field_0x15a8;
};

void fn_710046f678(UnkNode_710046f678* self) {
    fn_71003ace0c(self);
    self->field_0x15a8 = 0;
    self->field_0x15a0 = 0;
}
