// Copy assignment of a record of plain fields (an assignment to itself changes nothing).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_71004ccb78.h"

UnkRecord_71004ccb78* fn_71004ccb78(UnkRecord_71004ccb78* self, const UnkRecord_71004ccb78* other) {
    if (self != other)
        *self = *other;
    return self;
}
