#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMinimapManagerView.h"
#include "types.h"

struct UnkMinimapNodeItems {
    u32 count;
    alignas(4) u8 storage[4 * sizeof(UnkMinimapNodeItem)];  // 0x4

    UnkMinimapNodeItem* items() { return reinterpret_cast<UnkMinimapNodeItem*>(storage); }
    UnkMinimapNodeItem* begin() { return items(); }
    UnkMinimapNodeItem* end() { return items() + count; }
};
static_assert(sizeof(UnkMinimapNodeItems) == 0x15e4, "layout");
