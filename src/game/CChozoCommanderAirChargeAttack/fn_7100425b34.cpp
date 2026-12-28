// Destructor body: runs the base destructor (fn_7100424b58), then, when the weak handle at +0x80 still has a
// target, hands the target the object at +0x68 (fn_710117b3f0) and drops the handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkSelf_425b34 {
    u8 pad_0x0[0x68];
    u8 field_0x68[0x18];
    WeakHandle* field_0x80;
};

void fn_7100424b58(UnkSelf_425b34* self);

void fn_7100425b34(UnkSelf_425b34* self) {
    fn_7100424b58(self);
    if (WeakHandle* handle = self->field_0x80) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x68);
        ResetRef(&self->field_0x80);
    }
}
