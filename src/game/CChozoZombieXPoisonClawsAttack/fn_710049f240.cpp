// Copy assignment of a record: unless it is assigned to itself, copies its plain fields from `other`
// and makes the weak reference at +0x50 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_49f0c8.h"

struct UnkRecord_49f240 : UnkRecord_49f0c8 {};

UnkRecord_49f240* fn_710049f240(UnkRecord_49f240* self, const UnkRecord_49f240* other) {
    if (self != other)
        *self = *other;
    return self;
}
