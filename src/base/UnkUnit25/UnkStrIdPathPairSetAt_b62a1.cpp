// Unit 25: the "set element at index" functions (slots 0x140 and 0x148 of the reflected collection
// type) of an array (base::global::CRntVector's layout) of string id and file-path id pairs, in the shape of
// src/game/animtree/CAnimTreeDef/CAnimTreeDef_IdPairSetAt_b49.cpp: an index past the end of a
// growable array first reserves (fn_710001e4e8) and constructs the new pairs as copies of the empty
// ids (base::global::CStrId::Empty(), g_empty_file_path_id), then the pair is assigned member by member.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU25.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

// The moved-from id is cleared through a union, so the pool is reloaded after the store.
union UnkIdSlot_b62a1 {
    StringPoolEntry* p;
};

template <StringPool*& Pool>
inline void CopyAssignId_b62a1(StringPoolEntry*& data, StringPoolEntry* const& other) {
    if (data != other) {
        StringPoolEntry* d = other;
        StringPool* pool = Pool;
        if (d != &pool->empty)
            ++d->ref_count;
        if (data != &pool->empty) {
            --data->ref_count;
            if (data->ref_count == 0)
                StringPool_Release(pool, data);
        }
        data = d;
    }
}

struct UnkPairId_b62a1 : base::global::CStrId {
    UnkPairId_b62a1() : CStrId(base::global::CStrId::Empty()) {}
    UnkPairId_b62a1& operator=(const UnkPairId_b62a1& other) {
        CStrId::operator=(other);
        return *this;
    }
    UnkPairId_b62a1& operator=(UnkPairId_b62a1&& other) {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
        reinterpret_cast<UnkIdSlot_b62a1*>(&data)->p = other.data;
        other.data = &g_string_pool->empty;
        return *this;
    }
};

struct UnkPairPath_b62a1 : base::global::FilePathStrIdBase {
    UnkPairPath_b62a1() {}
    UnkPairPath_b62a1& operator=(const UnkPairPath_b62a1& other) {
        CopyAssignId_b62a1<g_file_path_pool>(data, other.data);
        return *this;
    }
    UnkPairPath_b62a1& operator=(UnkPairPath_b62a1&& other) {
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
        other.data = &pool->empty;
        return *this;
    }
};

struct UnkIdPathPair_b62a1 {
    UnkPairId_b62a1 id;
    UnkPairPath_b62a1 path;

    // The path is copied from the empty path id in the body (its load comes before the member's
    // address).
    UnkIdPathPair_b62a1() {
        path.data = g_empty_file_path_id.data;
        if (&g_file_path_pool->empty != path.data)
            ++path.data->ref_count;
    }
};

// Signature as src/base/UnkUnit25/UnkStrIdPathPairVecReserve_b45.cpp defines it.
struct UnkStrIdPathPairVec_b45a1;

static inline void Grow_b62a1(base::global::CRntVector<UnkIdPathPair_b62a1>* self, u32 index) {
    u32 capacity = self->capacity;
    if (capacity <= index && self->step != 0)
        capacity = self->GrownCapacity(index);
    fn_710001e4e8(reinterpret_cast<UnkStrIdPathPairVec_b45a1*>(self), capacity);
    u32 n = index + 1;
    fn_710001e4e8(reinterpret_cast<UnkStrIdPathPairVec_b45a1*>(self), n);
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkIdPathPair_b62a1();
    self->count = n;
}

void fn_710001de1c(base::global::CRntVector<UnkIdPathPair_b62a1>* self, const u32* index,
                   const UnkIdPathPair_b62a1* value) {
    u32 i = *index;
    if (self->grow_on_access && self->count <= i)
        Grow_b62a1(self, i);
    self->data[i] = *value;
}

void fn_710001dffc(base::global::CRntVector<UnkIdPathPair_b62a1>* self, const u32* index, UnkIdPathPair_b62a1* value) {
    u32 i = *index;
    if (self->grow_on_access && self->count <= i)
        Grow_b62a1(self, i);
    self->data[i] = static_cast<UnkIdPathPair_b62a1&&>(*value);
}
