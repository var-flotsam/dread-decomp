// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0xa0 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_42a63c.h"

UnkRecord_42a63c& UnkRecord_42a63c::operator=(const UnkRecord_42a63c& other) = default;
