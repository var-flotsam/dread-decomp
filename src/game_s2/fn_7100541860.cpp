// Makes the weak reference at +0x29558 refer to the weak handle of `other` (created on first use), or
// to nothing when `other` is null or has no handle slot, then runs fn_71005416bc on `self` with the flag set (a tail call: its result is this one's).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkSelf_541860 {
    u8 pad_0x0[0x29558];
    WeakHandle* field_0x29558;
};

struct UnkStepper;
bool fn_71005416bc(UnkStepper* self, bool flag);

bool fn_7100541860(UnkSelf_541860* self, UnkWeakTarget* other) {
    WeakHandle* handle = other ? GetWeakHandle(other) : nullptr;
    AssignRef(&self->field_0x29558, handle);
    return fn_71005416bc(reinterpret_cast<UnkStepper*>(self), true);
}
