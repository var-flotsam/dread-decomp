// Destructor body: runs the base destructor (fn_7100394bd4), then, when the weak handle at +0x58 still has a
// target, hands the target the object at +0x40 (fn_710117b3f0) and drops the handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBehaviorTree.h"
#include "game_s2/WeakHandle.h"

struct UnkSelf_3e2ea8 {
    u8 pad_0x0[0x40];
    u8 field_0x40[0x18];
    WeakHandle* field_0x58;
};

void fn_71003e2ea8(UnkSelf_3e2ea8* self) {
    fn_7100394bd4(self);
    if (WeakHandle* handle = self->field_0x58) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x40);
        ResetRef(&self->field_0x58);
    }
}
