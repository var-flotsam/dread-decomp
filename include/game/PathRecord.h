#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace navmesh_item_stage {

struct PathRecord {
    u64 field_0x0;
    u8 data[0x100];
};
static_assert(sizeof(PathRecord) == 0x108, "PathRecord layout");

}  // namespace navmesh_item_stage
