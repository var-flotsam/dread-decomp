// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x90 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_42e158.h"

UnkRecord_42e158& UnkRecord_42e158::operator=(const UnkRecord_42e158& other) = default;
