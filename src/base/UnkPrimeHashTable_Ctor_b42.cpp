// The constructor of a hash table whose bucket count is rounded up to a prime, one copy per unit
// (the first in malloc's unit, the others in base::reflection's): the allocator (the given one or
// the default) and the flags, a cleared word, a base::global::CRntVector of bucket pointers (step 10, the
// given flags, the allocator asked for a second time when none was given) and two cleared
// pointers; the bucket array is then resized to the requested count, or the next prime above it,
// with the new buckets cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "base/global/timeline/CEvent.h"
#include "types.h"

struct UnkPrimeBucket_b42a1;

struct UnkPrimeHashTable_b42a1 {
    base::IAllocator* allocator0;
    u32 flags0;
    u32 field_0xc;
    UnkPrimeBucket_b42a1** data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x24;
    u32 flags;
    base::IAllocator* allocator;
    void* field_0x38;
    void* field_0x40;

    __attribute__((always_inline)) UnkPrimeHashTable_b42a1(u32 n, base::IAllocator* alloc, u32 fl) {
        if (alloc) {
            allocator0 = alloc;
            flags0 = fl;
            field_0xc = 0;
            data = nullptr;
            count = 0;
            capacity = 0;
            step = 10;
            field_0x24 = true;
            flags = fl;
        } else {
            allocator0 = GetDefaultAllocator();
            flags0 = fl;
            field_0xc = 0;
            data = nullptr;
            count = 0;
            capacity = 0;
            step = 10;
            field_0x24 = true;
            flags = fl;
            alloc = GetDefaultAllocator();
        }
        allocator = alloc;
        field_0x38 = nullptr;
        field_0x40 = nullptr;
        if (!fn_71000669a0(n))
            n = fn_7100066930(n);
        Resize(n);
    }

    void Resize(u32 n) {
        u32 c = count;
        if (c < n) {
            UnkPrimeBucket_b42a1** p;
            if (capacity < n) {
                p = static_cast<UnkPrimeBucket_b42a1**>(
                    allocator->Allocate((u64)n * sizeof(UnkPrimeBucket_b42a1*), 8, flags));
                if (data) {
                    memcpy(p, data, (u64)count * sizeof(UnkPrimeBucket_b42a1*));
                    allocator->Free(data);
                }
                c = count;
                data = p;
                capacity = n;
            } else {
                p = data;
            }
            memset(p + c, 0, (u64)(n - c) * sizeof(UnkPrimeBucket_b42a1*));
        } else if (c <= n) {
            return;
        }
        count = n;
    }
};

#define UNK_PRIME_HASH_TABLE_B42A1(addr)                                                       \
    void fn_##addr(void* self, u32 n, void* alloc, u32 flags) {                               \
        new (self) UnkPrimeHashTable_b42a1(n, static_cast<base::IAllocator*>(alloc), flags); \
    }

UNK_PRIME_HASH_TABLE_B42A1(710013208c)
UNK_PRIME_HASH_TABLE_B42A1(71001ede00)
UNK_PRIME_HASH_TABLE_B42A1(71001edf50)
UNK_PRIME_HASH_TABLE_B42A1(71001ee0a0)
UNK_PRIME_HASH_TABLE_B42A1(71001ee1f0)
