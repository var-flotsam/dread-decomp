// Copy of fn_7100251f78 (src/game/CActorComponent/fn_7100251f78.cpp) for word-sized values, naming its own callees and data (the
// comments are adapted from the original's): fn_71000df5ec. Shrink-to-fit of a container of two parallel arrays (values
// and string ids) sharing a count and capacity: both are reallocated to exactly `count`, the values copied, the ids
// copied and destroyed one by one, the old arrays freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::IAllocator;
using base::global::CStrId;

template <class V>
struct UnkStrIdTable {
    V* values;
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

template <class V>
__attribute__((always_inline)) static inline void ShrinkToFit(UnkStrIdTable<V>* self) {
    if (self->count == self->capacity)
        return;
    V* values = static_cast<V*>(self->allocator->Allocate((u64)self->count * sizeof(V), 8, self->flags));
    CStrId* ids = static_cast<CStrId*>(self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
    if (self->values) {
        __builtin_memcpy(values, self->values, (u64)self->count * sizeof(V));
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

void ShrinkU32StrIdTableToFit(UnkStrIdTable<u32>* self) { ShrinkToFit(self); }

// An identical copy (fn_710079cb54).
void ShrinkU32StrIdTableToCount(UnkStrIdTable<u32>* self) { ShrinkToFit(self); }
