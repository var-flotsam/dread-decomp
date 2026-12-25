// Grows an array of (string id, counted resource reference) pairs to `capacity` elements:
// base::global::CRntVector's Reserve written out, as fn_71000231f4 (src/base/UnkUnit27/
// UnkCountedRefVector_Reserve_b53.cpp) with a string id in front of the reference. Two copies:
// fn_71001d7b64 (unit 259) over the string pool and fn_71002682e8 (unit 351,
// navmesh::CDynamicSmartLinkGroup) over the file-path pool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace {

using base::global::StringPoolEntry;
using base::global::StringPool;

// A string id on `*Pool` that moves by taking the other's string (the other gets the empty one)
// and is released in two steps (decrement, then reload and test), as CStrId::Reset.
template <StringPool** Pool>
struct UnkMovedId_b58 {
    StringPoolEntry* data;

    UnkMovedId_b58(UnkMovedId_b58&& other) {
        data = other.data;
        other.data = &(*Pool)->empty;
    }
    ~UnkMovedId_b58() {
        if (StringPool* pool = *Pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = *Pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// As UnkCountedRef_b53.
struct UnkCountedRef_b58 {
    base::core::CAsset* ptr;

    UnkCountedRef_b58(UnkCountedRef_b58&& other) {
        ptr = nullptr;
        if (ptr != other.ptr) {
            base::core::CAsset* p = other.ptr;
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
    }
    ~UnkCountedRef_b58() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};

template <StringPool** Pool>
struct UnkNamedRef_b58 {
    UnkMovedId_b58<Pool> name;
    UnkCountedRef_b58 ref;
};

template <StringPool** Pool>
inline void Reserve(base::global::CRntVector<u8>* vector, u32 capacity) {
    using T = UnkNamedRef_b58<Pool>;
    auto* self = reinterpret_cast<base::global::CRntVector<T>*>(vector);
    if (self->capacity < capacity) {
        auto* p = static_cast<T*>(self->allocator->Allocate((u64)capacity * sizeof(T), 8, self->flags));
        if (self->data) {
            T* src = self->data;
            T* dst = p;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                new (dst) T(static_cast<T&&>(*src));
                src->~T();
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = capacity;
    }
}

}  // namespace

void fn_71001d7b64(base::global::CRntVector<u8>* vector, u32 capacity) {
    Reserve<&g_string_pool>(vector, capacity);
}

void fn_71002682e8(base::global::CRntVector<u8>* vector, u32 capacity) {
    Reserve<&g_file_path_pool>(vector, capacity);
}
