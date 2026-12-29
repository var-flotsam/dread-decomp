#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "types.h"

// A file-path id and 0x10 more bytes.
struct UnkPathRecord_l0025e8 {
    base::UnkStrIdMemberOf<g_file_path_pool> id;  // CFilePathStrId's pool
    u8 unk_0x8[0x10];
};
