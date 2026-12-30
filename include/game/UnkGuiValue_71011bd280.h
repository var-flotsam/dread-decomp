#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "types.h"

// The value type of the map at +0x140 of UnkGuiRoot (game/UnkGuiRoot.h). fn_71011bd280 moves one into a node.
struct UnkGuiValue_71011bd280 {
    base::UnkStrIdMemberOf<g_file_path_pool> path;
    base::global::CRntString field_0x8;
    u32 field_0x38;
    u8 field_0x3c;
};
