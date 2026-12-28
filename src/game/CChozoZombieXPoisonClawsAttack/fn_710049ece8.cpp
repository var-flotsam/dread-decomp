// Destructor body: runs the base destructor (fn_71003609b8), then, when the weak handle at +0x50 still has a
// target, hands the target the object at +0x38 (fn_710117b3f0) and drops the handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAttack.h"
#include "game_s2/WeakHandle.h"

struct UnkSelf_49ece8 : UnkAttackBase {
    u8 pad_0x20[0x18];
    u8 field_0x38[0x18];
    WeakHandle* field_0x50;
};

void fn_710049ece8(UnkSelf_49ece8* self) {
    fn_71003609b8(self);
    if (WeakHandle* handle = self->field_0x50) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x38);
        ResetRef(&self->field_0x50);
    }
}
