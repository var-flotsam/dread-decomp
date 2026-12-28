#pragma once

// Unit 25's pair of a string id and a file-path id, as the functions that build and resolve one use it
// (tools/tu_map.py unit 25).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

// The string id of a pair: a copy takes a reference before the old string is released.
struct UnkPairId_l01a39c {
    base::global::StringPoolEntry* data;

    UnkPairId_l01a39c& operator=(const UnkPairId_l01a39c& other) {
        base::global::StringPoolEntry* old = data;
        if (old != other.data) {
            base::global::StringPoolEntry* d = other.data;
            base::global::StringPool* pool = g_string_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (old != &pool->empty) {
                if (--old->ref_count == 0)
                    StringPool_Release(pool, old);
            }
            data = d;
        }
        return *this;
    }
};

// The file-path id of a pair, assigned as CFilePathStrId is.
struct UnkPairPath_l01a39c {
    base::global::StringPoolEntry* data;

    UnkPairPath_l01a39c& operator=(const UnkPairPath_l01a39c& other) {
        if (data != other.data) {
            base::global::StringPoolEntry* d = other.data;
            base::global::StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }
};

struct UnkPair_l01a39c {
    UnkPairId_l01a39c id;
    UnkPairPath_l01a39c path;

    UnkPair_l01a39c() { fn_710008d2a0(reinterpret_cast<UnkPathPairTemp_b45a1*>(this)); }
    UnkPair_l01a39c(const void* tag, const base::global::FilePathStrIdBase& path) {
        fn_710008d88c(reinterpret_cast<UnkStrIdPathPair*>(this), tag, &path);
    }
    explicit UnkPair_l01a39c(const UnkStrIdPathPair& ids) {
        fn_710008d830(reinterpret_cast<UnkStrIdPathPair*>(this), &ids);
    }
    UnkPair_l01a39c(const UnkPair_l01a39c& other) {
        fn_710008d830(reinterpret_cast<UnkStrIdPathPair*>(this), reinterpret_cast<const UnkStrIdPathPair*>(&other));
    }
    ~UnkPair_l01a39c() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(this)); }

    // The two ids as the pair type the out-of-line functions take.
    const UnkStrIdPathPair& Ids() const { return reinterpret_cast<const UnkStrIdPathPair&>(*this); }
};
