// Unit 2563: its copy of the equality of a small dictionary of string ids to arrays of u64
// (game/UnkNavElemMap_ovb0100.h; CNavMeshItemComponent's unit has the same, fn_71009c3d44).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavElemMap_ovb0100.h"
#include "types.h"

// Equal when both have the same keys with equal arrays.
bool fn_7100e5d6c0(const UnkNavElemMap_ovb0100* self, const UnkNavElemMap_ovb0100* other) {
    return ElemMapsEqual(self, other);
}
