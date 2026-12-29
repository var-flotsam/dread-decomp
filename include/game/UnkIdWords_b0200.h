#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// A string id and two words; moved with the id taken bitwise and the old one left empty, and released in
// two steps.
struct UnkIdWords_b0200 {
    base::global::StringPoolEntry* data;
    u32 field_0x8;
    u32 field_0xc;

    UnkIdWords_b0200(UnkIdWords_b0200&& other) {
        data = other.data;
        base::global::StringPoolEntry* empty = &g_string_pool->empty;
        other.data = empty;
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
    }
    ~UnkIdWords_b0200() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};
