// Node routine that calls fn_71002b2558 and releases the string id at +0x0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

struct UnkNode_2b24e8 {
    UnkStrIdTwoStep field_0x0;
    u8 pad_0x8[0x10];
    u8 field_0x18[1];
};

void fn_71002b2558(void*);

void fn_71002b24e8(UnkNode_2b24e8* self) {
    fn_71002b2558(self->field_0x18);
    self->field_0x0.~UnkStrIdTwoStep();
}
