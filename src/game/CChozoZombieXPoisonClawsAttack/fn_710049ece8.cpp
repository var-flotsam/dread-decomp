// Destructor body: runs the base destructor (fn_71003609b8), then, when the weak handle at +0x50 still has a
// target, hands the target the object at +0x38 (fn_710117b3f0) and drops the handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAttack.h"
#include "game/UnkLinkedAttack.h"
#include "game_s2/WeakHandle.h"

struct UnkSelf_49ece8;

void fn_710049ece8(UnkSelf_49ece8* self) {
    auto* attack = reinterpret_cast<UnkLinkedAttack*>(self);
    fn_71003609b8(attack);
    if (WeakHandle* handle = attack->field_0x50) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, attack->field_0x38);
        ResetRef(&attack->field_0x50);
    }
}
