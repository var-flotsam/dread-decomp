// Unit 311 of tools/tu_map.py (no reflected class): whether `flags` has every bit of `mask` (used
// by src/game_lo/fn_7100219ae0.cpp). Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkTU311.h"
#include "types.h"

bool AreAllMaskBitsSetInFlags(u32 flags, u32 mask) { return (mask & ~flags) == 0; }
