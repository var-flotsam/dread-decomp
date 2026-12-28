// Makes the weak reference at +0x20 refer to the weak handle of `other` (created on first use), or to
// nothing when `other` is null or has no handle slot, releasing what it referred to before.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkSelf_3b74a8 {
    u8 pad_0x0[0x20];
    WeakHandle* field_0x20;
};

void fn_71003b74a8(UnkSelf_3b74a8* self, UnkWeakTarget* other) {
    WeakHandle* handle = other ? GetWeakHandle(other) : nullptr;
    AssignRef(&self->field_0x20, handle);
}
