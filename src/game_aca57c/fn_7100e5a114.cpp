// Shrink-to-fit of a container of two parallel arrays (records and their string ids) sharing a
// count and capacity: both are reallocated to the count, the elements moved over (each source
// destroyed) and the old arrays freed.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkMovedArray.h"
#include "game/UnkTU2563.h"
#include "types.h"

using base::IAllocator;
using base::global::StringPoolEntry;

// A string id that is copied (taking a reference) and destroyed like base::UnkStrIdMember.
struct UnkTableId {
    StringPoolEntry* data;

    UnkTableId(const UnkTableId& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkTableId() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// Copied word by word (not as one block).
struct UnkRecordWords {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;

    UnkRecordWords(const UnkRecordWords& other) {
        field_0x0 = other.field_0x0;
        field_0x4 = other.field_0x4;
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
        field_0x10 = other.field_0x10;
        field_0x14 = other.field_0x14;
        field_0x18 = other.field_0x18;
        field_0x1c = other.field_0x1c;
        field_0x20 = other.field_0x20;
        field_0x24 = other.field_0x24;
    }
};

struct UnkRecord60 {
    u32 field_0x0[10];
    StringPoolEntry* id_0x28;
    StringPoolEntry* id_0x30;
    StringPoolEntry** ids;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x4c;
    u32 flags;
    base::IAllocator* allocator;

    // Takes over the ids (leaving the pool's empty string) and the array (leaving it empty).
    __attribute__((always_inline)) UnkRecord60(UnkRecord60&& other) {
        for (u32 i = 0; i < 10; ++i)
            field_0x0[i] = other.field_0x0[i];
        id_0x28 = other.id_0x28;
        StringPoolEntry* empty = &g_string_pool->empty;
        other.id_0x28 = empty;
        id_0x30 = other.id_0x30;
        other.id_0x30 = empty;
        ids = other.ids;
        count = other.count;
        capacity = other.capacity;
        step = other.step;
        field_0x4c = other.field_0x4c;
        flags = other.flags;
        allocator = other.allocator;
        other.ids = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
};

using UnkRecordTable = base::global::CRntSmallDictionary<UnkTableId, UnkRecord60>;

// NON_MATCHING(minor): the id copy loop addresses the source by index instead of a moving pointer
void fn_7100e5a114(UnkRecordTable* self) {
    if (self->count == self->capacity)
        return;
    UnkRecord60* records =
        static_cast<UnkRecord60*>(self->allocator->Allocate((u64)self->count * sizeof(UnkRecord60), 8, self->flags));
    UnkTableId* ids = static_cast<UnkTableId*>(self->allocator->Allocate((u64)self->count * sizeof(UnkTableId), 8, self->flags));
    if (UnkRecord60* old = self->values) {
        UnkRecord60* dst = records;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            new (dst) UnkRecord60(static_cast<UnkRecord60&&>(*old));
            fn_7100e4a1d0(old);
        }
        self->allocator->Free(self->values);
    }
    if (UnkTableId* old = self->keys) {
        for (u64 i = 0; (u32)i < self->count; ++i, ++old) {
            new (&ids[i]) UnkTableId(*old);
            old->~UnkTableId();
        }
        self->allocator->Free(self->keys);
    }
    self->values = records;
    self->keys = ids;
    self->capacity = self->count;
}
