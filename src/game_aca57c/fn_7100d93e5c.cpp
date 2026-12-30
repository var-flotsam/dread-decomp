// Constructors of a hash map with 11 buckets: a bucket array of node pointers (an engine array
// with growth step 10) and the node allocator and flags, both taking the given allocator or the
// default one. The buckets are resized to 11 empty ones (fn_7100db2fb4 and its copies). fn_7100d93e5c (the
// file's name), fn_7100d94bb0 and fn_7100d95904 match through src/base/UnkUnit27/UnkBucketTable_Ctor_b41.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "types.h"

using base::IAllocator;

struct UnkHashNode;

struct UnkHashBuckets {
    UnkHashNode** data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    IAllocator* allocator;

    void Resize(u32 n) {
        if (count < n) {
            if (capacity < n) {
                UnkHashNode** p =
                    static_cast<UnkHashNode**>(allocator->Allocate((u64)n * sizeof(UnkHashNode*), 8, flags));
                if (UnkHashNode** old = data) {
                    u64 j = 0;
                    for (u32 i = 0; i < count; ++i, ++j)
                        memcpy(&p[j], &old[j], sizeof(UnkHashNode*));
                    allocator->Free(data);
                }
                capacity = n;
                data = p;
            }
            for (u32 i = count; i < n; ++i)
                data[i] = nullptr;
            count = n;
        } else if (n < count) {
            count = n;
        }
    }
};

struct UnkHashMap {
    UnkHashBuckets buckets;
    s32 field_0x28;
    void* field_0x30;
    IAllocator* node_allocator;
    u32 node_flags;
    u32 field_0x44;
    u32 field_0x48;

    // Everything but the bucket array's data, count and capacity.
    void SetUp(IAllocator* a, u32 flags) {
        buckets.step = 10;
        buckets.field_0x14 = true;
        buckets.flags = flags;
        if (a) {
            buckets.allocator = a;
            field_0x28 = -1;
            field_0x30 = nullptr;
            node_allocator = a;
        } else {
            buckets.allocator = GetDefaultAllocator();
            field_0x28 = -1;
            field_0x30 = nullptr;
            node_allocator = GetDefaultAllocator();
        }
        node_flags = flags;
        field_0x44 = 0;
        field_0x48 = 1;
    }
};

void fn_7100db2fb4(UnkHashMap* self, IAllocator* a, u32 flags) {
    self->buckets.data = nullptr;
    self->buckets.count = 0;
    self->buckets.capacity = 0;
    self->SetUp(a, flags);
    self->buckets.Resize(11);
}

void fn_7100eca5dc(UnkHashMap* self, IAllocator* a, u32 flags) {
    self->buckets.data = nullptr;
    self->buckets.count = 0;
    self->buckets.capacity = 0;
    self->SetUp(a, flags);
    self->buckets.Resize(11);
}

void fn_7100eca778(UnkHashMap* self, IAllocator* a, u32 flags) {
    self->buckets.data = nullptr;
    self->buckets.count = 0;
    self->buckets.capacity = 0;
    self->SetUp(a, flags);
    self->buckets.Resize(11);
}
