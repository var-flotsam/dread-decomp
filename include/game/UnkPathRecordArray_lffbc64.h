#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU2640PathData.h"
#include "types.h"

// A file-path id that can be copied (retaining it) or moved from; its destructor releases in two
// steps, as CStrId::Reset does.
struct UnkMovablePathId_lffbc64 : base::global::StrIdBase {
    UnkMovablePathId_lffbc64(const UnkMovablePathId_lffbc64& other) : StrIdBase(other) {
        if (&g_file_path_pool->empty != data)
            ++data->ref_count;
    }
    UnkMovablePathId_lffbc64(UnkMovablePathId_lffbc64&& other) : StrIdBase(other) {
        other.data = &g_file_path_pool->empty;
    }
    ~UnkMovablePathId_lffbc64() {
        if (base::global::StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// A file-path id and its data; a move takes the other's id.
struct UnkPathRecord_lffbc64 {
    UnkMovablePathId_lffbc64 id;
    UnkTU2640PathData data;  // 0x8

    UnkPathRecord_lffbc64(const UnkPathRecord_lffbc64& other) : id(other.id), data(other.data) {}
    UnkPathRecord_lffbc64(UnkPathRecord_lffbc64&& other)
        : id(static_cast<UnkMovablePathId_lffbc64&&>(other.id)), data(other.data) {}
};
static_assert(sizeof(UnkPathRecord_lffbc64) == 0x18);

struct UnkPathRecordArray_lffbc64 {
    UnkPathRecord_lffbc64* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;
};
