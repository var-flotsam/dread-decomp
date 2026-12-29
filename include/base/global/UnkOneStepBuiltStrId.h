#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// A string id built from a string out of line (fn_7100000850); released in one step, as UnkOneStepStrId
// (base/global/UnkOneStepStrId.h) is.
struct UnkOneStepBuiltStrId {
    base::global::StringPoolEntry* data;

    explicit UnkOneStepBuiltStrId(const base::global::CRntString& str) {
        CStrId_ConstructFromRntString(reinterpret_cast<base::global::StrIdBase*>(this), str, true);
    }
    ~UnkOneStepBuiltStrId() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};
