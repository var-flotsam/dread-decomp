// Destructor body: runs the base destructor (fn_7100494c98), then, when the weak handle at +0x68 still has a
// target, hands the target the object at +0x50 (fn_710117b3f0) and drops the handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkSelf_4818b0 {
    u8 pad_0x0[0x50];
    u8 field_0x50[0x18];
    WeakHandle* field_0x68;
};

void fn_7100494c98(UnkSelf_4818b0* self);

void fn_71004818b0(UnkSelf_4818b0* self) {
    fn_7100494c98(self);
    if (WeakHandle* handle = self->field_0x68) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x50);
        ResetRef(&self->field_0x68);
    }
}
