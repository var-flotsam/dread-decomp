// More copies of fn_71001ee1f0 (src/base/UnkPrimeHashTable_Ctor_b42.cpp), the constructor of a hash table
// whose bucket count is rounded up to a prime, in further units.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPrimeSizedPointers_71001ee1f0.h"
#include "base/global/CRntVector.h"
#include "types.h"

#define UNK_PRIME_HASH_TABLE_B43A3(addr)                                                       \
    void fn_##addr(void* self, u32 n, void* alloc, u32 flags) {                               \
        new (self) UnkPrimeSizedPointers_71001ee1f0(n, static_cast<base::IAllocator*>(alloc), flags); \
    }

UNK_PRIME_HASH_TABLE_B43A3(7100de5794)
UNK_PRIME_HASH_TABLE_B43A3(7100de5e48)
UNK_PRIME_HASH_TABLE_B43A3(71010f8a48)
UNK_PRIME_HASH_TABLE_B43A3(710119c080)
