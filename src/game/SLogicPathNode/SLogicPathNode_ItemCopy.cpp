// SLogicPathNode unit: the 0x50-byte element's copy constructor out of line (UnkItem,
// include/game_s2/UnkItem50.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game_s2/UnkItem50.h"

void fn_710105cee8(UnkItem* self, const UnkItem* other) { new (self) UnkItem(*other); }
