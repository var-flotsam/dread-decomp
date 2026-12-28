#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "types.h"

// A path id and the link to the next one.
struct UnkListedPath_b0248 {
    base::UnkStrIdMemberOf<g_file_path_pool> id;
    UnkListedPath_b0248* next;
};
