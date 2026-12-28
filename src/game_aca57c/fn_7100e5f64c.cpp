// Copy-assignment of containers of two parallel arrays (records with out-of-line copy
// constructors, and string ids) sharing a count and capacity: clears this one, reallocates
// when the capacities differ, then copy-constructs the records and the ids. One container type
// per record size, each with its own clear, free, allocate and record copy functions.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

template <u32 Size>
struct UnkRecordN {
    u8 unk_0x0[Size];
};

template <u32 Size>
struct UnkRecordIdArray_7100e5f64c {
    UnkRecordN<Size>* records;
    CStrId* ids;
    u32 count;
    u32 capacity;
};

template <u32 Size, void (*Clear)(UnkRecordIdArray_7100e5f64c<Size>*), void (*Free)(UnkRecordIdArray_7100e5f64c<Size>*),
          void (*Allocate)(UnkRecordIdArray_7100e5f64c<Size>*, u32), void (*CopyRecord)(UnkRecordN<Size>*, const UnkRecordN<Size>*)>
static inline UnkRecordIdArray_7100e5f64c<Size>* Assign(UnkRecordIdArray_7100e5f64c<Size>* self,
                                                                            const UnkRecordIdArray_7100e5f64c<Size>& other) {
    if (self == &other)
        return self;
    Clear(self);
    if (other.count != self->capacity) {
        Free(self);
        Allocate(self, other.count);
    }
    self->count = other.count;
    for (u64 i = 0; i < self->count; ++i)
        CopyRecord(&self->records[i], &other.records[i]);
    self->count = other.count;
    for (u64 i = 0; i < self->count; ++i) {
        // A bitwise copy (the original reloads the count after it), then the reference.
        base::global::StringPoolEntry* data = other.ids[i].data;
        __builtin_memcpy(&self->ids[i], &data, sizeof(data));
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    return self;
}

#define ASSIGN(addr, size, clear, free, allocate, copy)                                               \
    void clear(UnkRecordIdArray_7100e5f64c<size>* self);                                                         \
    void free(UnkRecordIdArray_7100e5f64c<size>* self);                                                          \
    void allocate(UnkRecordIdArray_7100e5f64c<size>* self, u32 capacity);                                        \
    void copy(UnkRecordN<size>* dst, const UnkRecordN<size>* src);                                    \
    UnkRecordIdArray_7100e5f64c<size>* fn_##addr(UnkRecordIdArray_7100e5f64c<size>* self, const UnkRecordIdArray_7100e5f64c<size>& other) { \
        return Assign<size, clear, free, allocate, copy>(self, other);                                \
    }

ASSIGN(7100e5f64c, 0xa8, fn_7100e4ed10, fn_7100e5f748, fn_7100e5f348, fn_7100e509a4)
ASSIGN(7100e610e0, 0x80, fn_7100e4eb8c, fn_7100e611dc, fn_7100e60df4, fn_7100e5190c)
ASSIGN(7100eb1570, 0x28, fn_7100eb1824, fn_7100eb166c, fn_7100b48944, fn_7100eafa60)
