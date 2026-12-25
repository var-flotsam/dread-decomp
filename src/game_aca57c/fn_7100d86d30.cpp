// Shrink-to-fit of a container of two parallel arrays (pointer-sized values and string ids)
// sharing a count and capacity: both are reallocated to exactly `count`, the values copied,
// the ids copied and destroyed one by one, the old arrays freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::IAllocator;
using base::global::CStrId;

using UnkStrIdTable = base::global::CRntSmallDictionary<CStrId, void*>;

// CStrId's destructor, decrementing and testing in two steps (the original reloads the id
// after the decrement).
static inline void Release(CStrId* id) {
    using namespace base::global;
    if (StringPool* pool = g_string_pool) {
        if (id->data && id->data != &pool->empty) {
            --id->data->ref_count;
            if (id->data->ref_count == 0) {
                StringPool_Release(pool, id->data);
                pool = g_string_pool;
            }
        }
        id->data = &pool->empty;
    }
}

void ShrinkStrIdPointerDictionaryToFit(UnkStrIdTable* self) {
    if (self->count == self->capacity)
        return;
    void** values = static_cast<void**>(self->allocator->Allocate((u64)self->count * sizeof(void*), 8, self->flags));
    CStrId* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
    if (self->values) {
        __builtin_memcpy(values, self->values, (u64)self->count * sizeof(void*));
        self->allocator->Free(self->values);
    }
    if (CStrId* old = self->keys) {
        CStrId* dst = ids;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) CStrId(*old);
            Release(old);
        }
        self->allocator->Free(self->keys);
    }
    self->values = values;
    self->keys = ids;
    self->capacity = self->count;
}
