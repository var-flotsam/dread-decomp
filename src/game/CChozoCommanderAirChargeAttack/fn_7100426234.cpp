// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x80 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_426234.h"

UnkRecord_426234& UnkRecord_426234::operator=(const UnkRecord_426234& other) = default;
