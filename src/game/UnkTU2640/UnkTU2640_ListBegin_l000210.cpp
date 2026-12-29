// Unit 2640: the begin of a reflected keyed linked list: the iterator points at the list's first node and its
// current pair refers to that node's key and element, or is reset when the list is empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2640.h"
#include "game/UnkTU2640List.h"
#include "game/UnkTU2640ListIter.h"

void fn_7101000210(const UnkTU2640List* list, UnkTU2640ListIter<fn_7100ff4350>* it) { it->Begin(list); }
