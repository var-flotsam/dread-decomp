#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// String data whose count is a plain member: the original keeps the pool's empty entry in a
// register across the increments.
struct UnkStringData_710071faf4 {
    u8 unk_0x0[0x8];
    s32 ref_count;
};

// Pool is the pool's global pointer: g_string_pool for string ids, g_file_path_pool for file-path ids.
template <base::global::StringPool** Pool>
struct UnkStringRef_710071faf4 {
    UnkStringData_710071faf4* data;
    UnkStringRef_710071faf4(const UnkStringRef_710071faf4& other) : data(other.data) {
        if (&(*Pool)->empty != reinterpret_cast<base::global::StringPoolEntry*>(data))
            ++data->ref_count;
    }
};
