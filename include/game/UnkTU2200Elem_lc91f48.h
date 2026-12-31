#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkDestructors.h"

struct UnkTU2200Elem_lc91f48 {
    base::UnkStrIdMember name;                         // 0x0
    u32 field_0x8;
    base::UnkStrIdMemberOf<g_file_path_pool> path;     // 0x10
    base::UnkStrIdMember ids[3];                       // 0x18
    u64 field_0x30;
    u32 field_0x38;

    UnkTU2200Elem_lc91f48(UnkTU2200Elem_lc91f48&& o) = default;
};
