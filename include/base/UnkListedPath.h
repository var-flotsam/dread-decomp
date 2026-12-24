// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "base/UnkDestructors.h"
#include "types.h"

// UnkListedPath and UnkFilePathList as src/base/file/CPackManagerDevice.cpp defines them.
// A listed path (a node of UnkFilePathList).
struct UnkListedPath {
    base::UnkStrIdMemberOf<g_file_path_pool> id;
    UnkListedPath* next;
};
