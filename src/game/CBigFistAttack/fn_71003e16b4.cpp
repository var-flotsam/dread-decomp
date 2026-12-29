// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x50 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_3e16b4.h"

UnkRecord_3e16b4* fn_71003e16b4(UnkRecord_3e16b4* self, const UnkRecord_3e16b4* other) {
    *self = *other;
    return self;
}
