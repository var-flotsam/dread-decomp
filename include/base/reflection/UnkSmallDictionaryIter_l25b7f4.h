#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkRecord_l25b7f4.h"
#include "types.h"

// Releases an id whose storage is about to go away, leaving the empty id.
static inline void ReleaseKey(base::global::CStrId& key) {
    if (base::global::StringPool* pool = g_string_pool) {
        base::global::StringPoolEntry* data = key.data;
        if (data && data != &pool->empty) {
            if (--data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = g_string_pool;
            }
        }
        key.data = &pool->empty;
    }
}

// An iterator over a small dictionary of records by string id: the (key, record) pair it refers to, or owns a copy of.
struct UnkSmallDictionaryIter_l25b7f4 {
    struct Value {
        base::global::CStrId key;
        UnkRecord_l25b7f4 element;
    };
    struct Ref {
        base::global::CStrId* key;
        UnkRecord_l25b7f4* element;
    };
    union {
        Value value;
        Ref ref;
    };
    s32 state;

    UnkSmallDictionaryIter_l25b7f4(base::global::CStrId* k, UnkRecord_l25b7f4* e) {
        state = 2;
        ref.key = k;
        ref.element = e;
    }
    ~UnkSmallDictionaryIter_l25b7f4() {
        if (state == 1) {
            value.element.~UnkRecord_l25b7f4();
            ReleaseKey(value.key);
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
};
