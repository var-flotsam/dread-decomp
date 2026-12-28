// Destructor body: runs the base destructor (fn_71004936a0), then, when the weak handle at +0x60 still has a
// target, hands the target the object at +0x48 (fn_710117b3f0) and drops the handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CChozoWarriorAttack.h"
#include "game_s2/WeakHandle.h"

struct UnkSelf_7100480928 {
    u8 pad_0x0[0x48];
    u8 field_0x48[0x18];
    WeakHandle* field_0x60;
};

void CChozoWarriorXChangeWallAttack_UnlinkTrackedObjectCallback(UnkSelf_7100480928* self) {
    fn_71004936a0(self);
    if (WeakHandle* handle = self->field_0x60) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x48);
        ResetRef(&self->field_0x60);
    }
}
