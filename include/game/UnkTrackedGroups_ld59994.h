#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTrackedGroup_ld59994.h"
#include "types.h"

struct UnkTrackedGroups_ld59994 {
    u32 count;
    u8 storage[16 * sizeof(UnkTrackedGroup_ld59994)];

    UnkTrackedGroup_ld59994* begin() { return reinterpret_cast<UnkTrackedGroup_ld59994*>(storage); }
    UnkTrackedGroup_ld59994* end() { return begin() + count; }
};
