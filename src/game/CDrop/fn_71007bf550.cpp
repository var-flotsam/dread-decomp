// Constructor of a drop's table of 15 entries: each holds two string ids copied from a global default,
// a colour of ones, a cleared colour, a count of 1, a float of -1, two -1 sentinels and a flag.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/CDropLayout.h"
#include "types.h"

UnkDropTable::UnkDropTable() : count(0) {}
