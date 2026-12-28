// Copies of fn_7100d86d30 (src/game_aca57c/fn_7100d86d30.cpp), which the binary
// repeats at other addresses: fn_7100251f78, fn_710104b27c, fn_71010c6b78.
// Shrink-to-fit of a container of two parallel arrays (pointer-sized values and string ids)
// sharing a count and capacity: both are reallocated to exactly `count`, the values copied,
// the ids copied and destroyed one by one, the old arrays freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::IAllocator;
using base::global::CStrId;

struct UnkStrIdTable_7100251f78 {
    void** values;
    CStrId* ids;
    u32 count;
    u32 capacity;
    u32 field_0x18;
    u32 flags;
    IAllocator* allocator;
};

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

void fn_7100251f78(UnkStrIdTable_7100251f78* self) {
    if (self->count == self->capacity)
        return;
    void** values = static_cast<void**>(self->allocator->Allocate((u64)self->count * sizeof(void*), 8, self->flags));
    CStrId* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
    if (self->values) {
        __builtin_memcpy(values, self->values, (u64)self->count * sizeof(void*));
        self->allocator->Free(self->values);
    }
    if (CStrId* old = self->ids) {
        CStrId* dst = ids;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) CStrId(*old);
            Release(old);
        }
        self->allocator->Free(self->ids);
    }
    self->values = values;
    self->ids = ids;
    self->capacity = self->count;
}

void fn_710104b27c(UnkStrIdTable_7100251f78* self) {
    if (self->count == self->capacity)
        return;
    void** values = static_cast<void**>(self->allocator->Allocate((u64)self->count * sizeof(void*), 8, self->flags));
    CStrId* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
    if (self->values) {
        __builtin_memcpy(values, self->values, (u64)self->count * sizeof(void*));
        self->allocator->Free(self->values);
    }
    if (CStrId* old = self->ids) {
        CStrId* dst = ids;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) CStrId(*old);
            Release(old);
        }
        self->allocator->Free(self->ids);
    }
    self->values = values;
    self->ids = ids;
    self->capacity = self->count;
}

void fn_71010c6b78(UnkStrIdTable_7100251f78* self) {
    if (self->count == self->capacity)
        return;
    void** values = static_cast<void**>(self->allocator->Allocate((u64)self->count * sizeof(void*), 8, self->flags));
    CStrId* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
    if (self->values) {
        __builtin_memcpy(values, self->values, (u64)self->count * sizeof(void*));
        self->allocator->Free(self->values);
    }
    if (CStrId* old = self->ids) {
        CStrId* dst = ids;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) CStrId(*old);
            Release(old);
        }
        self->allocator->Free(self->ids);
    }
    self->values = values;
    self->ids = ids;
    self->capacity = self->count;
}

