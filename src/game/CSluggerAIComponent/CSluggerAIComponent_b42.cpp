// CSluggerAIComponent unit: fn_71006c59d8, another copy of the 11-bucket table constructor (original
// fn_71002f75ac in src/base/UnkUnit27/UnkBucketTable_Ctor_b41.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "types.h"

struct UnkBucket_b42a2;

// base::global::CRntVector's layout, without its member initialisers.
struct UnkBucketArray_b42a2 {
    UnkBucket_b42a2** data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

struct UnkBucketTable_b42a2 {
    UnkBucketArray_b42a2 buckets;
    s32 field_0x28;
    void* field_0x30;
    base::IAllocator* allocator;
    u32 flags;
    u32 field_0x44;
    u32 field_0x48;

    __attribute__((always_inline)) UnkBucketTable_b42a2(base::IAllocator* alloc, u32 fl) {
        buckets.data = nullptr;
        buckets.count = 0;
        buckets.capacity = 0;
        buckets.step = 10;
        buckets.field_0x14 = true;
        buckets.flags = fl;
        if (alloc) {
            buckets.allocator = alloc;
            field_0x28 = -1;
            field_0x30 = nullptr;
            allocator = alloc;
        } else {
            buckets.allocator = GetDefaultAllocator();
            field_0x28 = -1;
            field_0x30 = nullptr;
            allocator = GetDefaultAllocator();
        }
        flags = fl;
        field_0x44 = 0;
        field_0x48 = 1;
        Resize(11);
    }

    void Resize(u32 n) {
        if (buckets.count < n) {
            if (buckets.capacity < n) {
                UnkBucket_b42a2** p = static_cast<UnkBucket_b42a2**>(
                    buckets.allocator->Allocate((u64)n * sizeof(UnkBucket_b42a2*), 8, buckets.flags));
                if (UnkBucket_b42a2** old = buckets.data) {
                    u64 j = 0;
                    for (u32 i = 0; i < buckets.count; ++i, ++j)
                        memcpy(&p[j], &old[j], sizeof(UnkBucket_b42a2*));
                    buckets.allocator->Free(buckets.data);
                }
                buckets.capacity = n;
                buckets.data = p;
            }
            for (u32 i = buckets.count; i < n; i++)
                buckets.data[i] = nullptr;
            buckets.count = n;
        } else if (n < buckets.count) {
            buckets.count = n;
        }
    }
};

void fn_71006c59d8(void* self, void* alloc, u32 flags) {
    new (reinterpret_cast<UnkBucketTable_b42a2*>(self))
        UnkBucketTable_b42a2(static_cast<base::IAllocator*>(alloc), flags);
}
