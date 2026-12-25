#pragma once

// UnkPathIdList_7100d94220: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkPathIdList_7100d94220 : base::global::CRntVector<base::global::CFilePathStrId> {
    explicit UnkPathIdList_7100d94220(u32 flags) : base::global::CRntVector<base::global::CFilePathStrId>(flags) {}

    UnkPathIdList_7100d94220(UnkPathIdList_7100d94220&&);  // elided (returned in place)
    void Reserve(u32 capacity);  // fn_7100018450

    __attribute__((always_inline)) void Append(const base::global::CFilePathStrId& id) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        // Copied bitwise, then the reference taken: count is reloaded after the store.
        base::global::CFilePathStrId* slot = &data[count];
        base::global::StringPoolEntry* value = id.data;
        __builtin_memcpy(slot, &value, sizeof(value));
        if (&g_file_path_pool->empty != value)
            ++value->ref_count;
        ++count;
    }
};
