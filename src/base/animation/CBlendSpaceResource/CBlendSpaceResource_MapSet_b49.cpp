// base::animation::CBlendSpaceResource's unit (tools/tu_map.py unit 14): the setter its reflected
// map of resources by index points at (fn_710000e0e0). The value under the key (found or added by
// fn_710000efe0) is assigned (or moved, fn_710000e1b8) member by member: a word, a file-path id and a counted resource
// reference (the members of src/base/animation/CBlendSpaceResource/CBlendSpaceResource_Assign.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/UnkBlendTarget_710000e1b8.h"
#include "types.h"

struct UnkBlendSpaceEntry_b49a1;
struct UnkBlendSpaceMap_b49a1;
UnkBlendTarget_710000e1b8* fn_710000efe0(UnkBlendSpaceMap_b49a1* self, u32 key);  // find or add

void fn_710000e0e0(UnkBlendSpaceMap_b49a1* self, const u32* key, const UnkBlendSpaceEntry_b49a1* value) {
    *fn_710000efe0(self, *key) = *reinterpret_cast<const UnkBlendTarget_710000e1b8*>(value);
}

// The same with the value moved in (fn_710000e1b8): the reference has no move, so it is copied.
void fn_710000e1b8(UnkBlendSpaceMap_b49a1* self, const u32* key, UnkBlendSpaceEntry_b49a1* value) {
    *fn_710000efe0(self, *key) = reinterpret_cast<UnkBlendTarget_710000e1b8&&>(*value);
}
