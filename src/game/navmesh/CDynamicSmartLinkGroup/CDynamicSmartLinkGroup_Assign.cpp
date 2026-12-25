// navmesh::CDynamicSmartLinkGroup (name from reflection,
// src/reflection/navmesh_CDynamicSmartLinkGroup.cpp): the copy and move assignments its descriptor points at
// (0x10 bytes: a file-path id and a counted resource reference), and that of an iterator value over
// the same members. The member types have external linkage: in an anonymous namespace the path id's loads come out
// in the other order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

// A file-path id copied in: `data` is read before `other.data`, and the released id is reloaded
// for the release call (as CStrId's copy assignment, on the file-path pool).
struct UnkSmartLinkGroupPathId {
    base::global::StringPoolEntry* data;

    UnkSmartLinkGroupPathId& operator=(const UnkSmartLinkGroupPathId& other) {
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
    // Moved in: the old id is released (decremented and tested in two steps) and the source gets
    // the empty id of the pool loaded again (as StrIdBase::MoveFrom).
    UnkSmartLinkGroupPathId& operator=(UnkSmartLinkGroupPathId&& other) {
        base::global::StringPool* pool = g_file_path_pool;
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
};

// A counted reference whose assignment reads the source pointer first.
struct UnkSmartLinkGroupRef {
    base::core::CAsset* ptr;

    UnkSmartLinkGroupRef& operator=(const UnkSmartLinkGroupRef& other) {
        base::core::CAsset* p = other.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
};

struct CDynamicSmartLinkGroupValue {
    UnkSmartLinkGroupPathId field_0x0;
    UnkSmartLinkGroupRef field_0x8;

    CDynamicSmartLinkGroupValue& operator=(const CDynamicSmartLinkGroupValue& other) {
        if (this != &other) {
            field_0x0 = other.field_0x0;
            field_0x8 = other.field_0x8;
        }
        return *this;
    }
    // The move assignment copies the reference.
    CDynamicSmartLinkGroupValue& operator=(CDynamicSmartLinkGroupValue&& other) {
        if (this != &other) {
            field_0x0 = static_cast<UnkSmartLinkGroupPathId&&>(other.field_0x0);
            field_0x8 = other.field_0x8;
        }
        return *this;
    }
};

void* fn_71002691f4(void* dst, const void* src) {
    return &(*static_cast<CDynamicSmartLinkGroupValue*>(dst) = *static_cast<const CDynamicSmartLinkGroupValue*>(src));
}
void* fn_71002692c8(void* dst, const void* src) {
    CDynamicSmartLinkGroupValue* d = static_cast<CDynamicSmartLinkGroupValue*>(dst);
    return &(*d = static_cast<CDynamicSmartLinkGroupValue&&>(*static_cast<CDynamicSmartLinkGroupValue*>(const_cast<void*>(src))));
}

// The same members as an element of a reflected collection (assigned member by member, no self
// check), and the copy assignment of its iterator value (base/UnkCollectionIter.h, u32 index).
struct UnkSmartLinkGroupElem {
    UnkSmartLinkGroupPathId field_0x0;
    UnkSmartLinkGroupRef field_0x8;
};

void* fn_71002673f8(void* dst, const void* src) {
    using V = base::UnkIterValue<UnkSmartLinkGroupElem, u32>;
    return &(*static_cast<V*>(dst) = *static_cast<const V*>(src));
}
