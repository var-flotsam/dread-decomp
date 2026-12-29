// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x90 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_4c3034.h"

UnkRecord_4c3034& UnkRecord_4c3034::operator=(const UnkRecord_4c3034& other) = default;
