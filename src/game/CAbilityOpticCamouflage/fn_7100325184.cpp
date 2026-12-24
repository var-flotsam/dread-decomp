// Makes the slot `out` refer to the weak handle of `self` (created on first use), releasing what it
// referred to before. Inferred names, layouts and comments are unchecked unless marked.
#include "game_s2/WeakHandle.h"

void fn_7100325184(UnkWeakTarget* self, WeakHandle** out) {
    AssignRef(out, GetWeakHandle(self));
}
