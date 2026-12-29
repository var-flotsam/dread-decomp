// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x60 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_467b2c.h"

UnkRecord_467b2c& UnkRecord_467b2c::operator=(const UnkRecord_467b2c& other) = default;
