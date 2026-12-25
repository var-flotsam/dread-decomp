// CCharacterMovement unit: drops the weak reference at +0x398 when it refers to `target`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkMovementRef_97a610 {
    u8 unk_0x0[0x398];
    WeakHandle* field_0x398;
};

void fn_710097a610(UnkMovementRef_97a610* self, UnkWeakTarget* target) {
    WeakHandle* handle = self->field_0x398;
    UnkWeakTarget* current = handle ? handle->target : nullptr;
    if (current == target)
        ResetRef(&self->field_0x398);
}
