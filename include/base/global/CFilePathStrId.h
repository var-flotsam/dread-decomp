#pragma once

// base::global::CFilePathStrId: a string id like CStrId, but over its own pool
// (g_file_path_pool). The name comes from reflection (fn_710000ad9c describes it). The
// constructor from a string is out of line (fn_71000166c8); copying and destruction are
// inline and follow CStrId's, on the other pool.
//
// EnsureFilePathPool and FilePathStrIdBase are names inferred from what matched code does with them,
// with no source; neither is the engine's name.
//
// Names, layouts and comments in this file: (checked #1409)

#include "base/global/CStrId.h"
#include "types.h"

// The file-path pool's size, buckets and nodes alike (44,000); the pool itself, g_file_path_pool, is
// declared in base/global/CStrId.h.
// The name is a guess.
u32 FilePathPool_Capacity();

namespace base::global {

// The file-path pool's counterpart of EnsureStringPool (the same storage type, another pool).
inline void EnsureFilePathPool() {
    static StringPoolStorage s_holder(FilePathPool_Capacity(), &g_file_path_pool);
    StringPool_InitHeap();
}

class CRntString;

}  // namespace base::global

// g_empty_text, the empty text, is declared in base/global/CStrId.h.

namespace base::global {

// The pointer, copied as a whole (a defaulted copy, as StrIdBase's).
struct FilePathStrIdBase {
    StringPoolEntry* data;
};

class CFilePathStrId : public FilePathStrIdBase {
public:
    // The global empty file-path id (g_empty_file_path_id, below): default paths are copied from it.
    static CFilePathStrId& Empty();

    CFilePathStrId(const char* str, bool flag);  // fn_71000166c8
    // The same constructor defined inline, on this pool (as StrIdBase's), in
    // base/global/StrIdInline.h.
    CFilePathStrId(StrIdInline, const char* str, bool flag);
    // From a string, out of line (fn_710001a270, below), as CStrId's.
    CFilePathStrId(const CRntString& str, bool flag);
    CFilePathStrId(const CFilePathStrId& other) : FilePathStrIdBase(other) {
        if (&g_file_path_pool->empty != data)
            ++data->ref_count;
    }
    // The same copy in another form, which a tag picks. Each tag and its definition are in a header of their
    // own that only the code using it includes (game/sound/SoundPathCopyTag.h).
    template <class Tag>
    CFilePathStrId(Tag, const CFilePathStrId& other);
    // As CStrId::ReleaseAndTake, on this pool (CEnvironmentData's move, fn_7100f44fd8).
    CFilePathStrId& operator=(CFilePathStrId&& other) {
        StringPool* pool = g_file_path_pool;
        if (pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
        data = other.data;
        other.data = &g_file_path_pool->empty;
        return *this;
    }
    // As CStrId's, on this pool: the new string gains a reference before the old one is released.
    CFilePathStrId& operator=(const CFilePathStrId& other) {
        if (data != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = g_file_path_pool;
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
    // The empty path, as the reflected default value builds it.
    CFilePathStrId() {
        data = nullptr;
        if (!g_file_path_pool)
            EnsureFilePathPool();
        data = &g_file_path_pool->empty;
    }
    // Releases in two steps, as CStrId's destructor does.
    ~CFilePathStrId() {
        if (StringPool* pool = g_file_path_pool) {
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

    // As CStrId's: the take into a slot that holds no id yet, leaving `other` the empty id and releasing
    // nothing (a dictionary relocating its records, fn_710001871c).
    static void MoveConstruct(CFilePathStrId* slot, CFilePathStrId& other) {
        slot->data = other.data;
        other.data = &g_file_path_pool->empty;
    }

    // Ids are equal when they share the pooled string.
    bool operator==(const CFilePathStrId& other) const { return data == other.data; }
    // The bucket hash of an id: its string's hash, folded to one word.
    u32 Hash() const {
        return data->Hash();
    }
};

}  // namespace base::global

// The file-path id's constructor from a CRntString (fn_710001a270), out of line: the string's cached
// CRC-64 (`key`) is the pool hash. The counterpart of fn_7100000850 on the file-path pool
// (src/base/global/CFilePathStrId.cpp).
void fn_710001a270(base::global::FilePathStrIdBase* self, const base::global::CRntString& str, bool flag);
inline base::global::CFilePathStrId::CFilePathStrId(const CRntString& str, bool flag) {
    fn_710001a270(this, str, flag);
}

// The global empty file-path id that default values copy (built by unit 1's static initialiser,
// fn_7100001480, src/base/global/UnkEmptyFilePathStrId.cpp).
extern base::global::CFilePathStrId g_empty_file_path_id;
inline base::global::CFilePathStrId& base::global::CFilePathStrId::Empty() { return g_empty_file_path_id; }
// A file-path id's destructor, as the static initialisers register it with __cxa_atexit.
void CFilePathStrId_Destroy(void* id);
