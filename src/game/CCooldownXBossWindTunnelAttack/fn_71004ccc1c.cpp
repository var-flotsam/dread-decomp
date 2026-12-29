// Copy assignment of a record of plain fields (an assignment to itself changes nothing).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_71004ccb78.h"

struct UnkRecord_71004ccc1c : UnkRecord_71004ccb78 {};

UnkRecord_71004ccc1c* fn_71004ccc1c(UnkRecord_71004ccc1c* self, const UnkRecord_71004ccc1c* other) {
    if (self != other)
        *self = *other;
    return self;
}
