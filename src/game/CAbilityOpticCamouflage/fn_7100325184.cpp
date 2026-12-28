// Makes the slot `out` refer to the weak handle of `self` (created on first use), releasing what it
// referred to before.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

void fn_7100325184(UnkWeakTarget* self, WeakHandle** out) {
    AssignRef(out, GetWeakHandle(self));
}
