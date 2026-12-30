// UnkTU2704 (CSpawnPointComponent's unit): copy-constructs the cached (index, callback set) value of an iterator,
// from one that owns its pair or refers to it; the copy owns its own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkCallbackSetIterValue.h"
#include "game/UnkLink_7101cb2880.h"
#include "types.h"

static_assert(__builtin_offsetof(UnkCallbackSetIterValue<UnkLink_7101cb2880>, state) == 0x48, "layout");

// CLEANUP(steering): disable_tail_calls: the shared assignment of the path is called, not jumped to
__attribute__((disable_tail_calls)) void fn_71011312cc(
    UnkCallbackSetIterValue<UnkLink_7101cb2880>* self,
    const UnkCallbackSetIterValue<UnkLink_7101cb2880>* other) {
    new (self) UnkCallbackSetIterValue<UnkLink_7101cb2880>(*other);
}
