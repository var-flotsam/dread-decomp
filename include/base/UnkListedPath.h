#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "types.h"

// UnkListedPath and UnkFilePathList as src/base/file/CPackManagerDevice.cpp defines them.
// A listed path (a node of UnkFilePathList).
struct UnkListedPath {
    base::UnkStrIdMemberOf<g_file_path_pool> id;
    UnkListedPath* next;
};
