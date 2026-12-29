// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x90 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_4caf24.h"

UnkRecord_4caf24* fn_71004caf24(UnkRecord_4caf24* self, const UnkRecord_4caf24* other) {
    *self = *other;
    return self;
}
