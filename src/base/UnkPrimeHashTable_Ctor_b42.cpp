// The constructor of a hash table whose bucket count is rounded up to a prime, one copy per unit
// (the first in malloc's unit, the others in base::reflection's): the allocator (the given one or
// the default) and the flags, a cleared word, a base::global::CRntVector of bucket pointers (step 10, the
// given flags, the allocator asked for a second time when none was given) and two cleared
// pointers; the bucket array is then resized to the requested count, or the next prime above it,
// with the new buckets cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPrimeSizedPointers_71001ee1f0.h"
#include "base/global/CRntVector.h"
#include "types.h"

#define UNK_PRIME_HASH_TABLE_B42A1(addr)                                                       \
    void fn_##addr(void* self, u32 n, void* alloc, u32 flags) {                               \
        new (self) UnkPrimeSizedPointers_71001ee1f0(n, static_cast<base::IAllocator*>(alloc), flags); \
    }

UNK_PRIME_HASH_TABLE_B42A1(710013208c)
UNK_PRIME_HASH_TABLE_B42A1(71001ede00)
UNK_PRIME_HASH_TABLE_B42A1(71001edf50)
UNK_PRIME_HASH_TABLE_B42A1(71001ee0a0)
UNK_PRIME_HASH_TABLE_B42A1(71001ee1f0)
