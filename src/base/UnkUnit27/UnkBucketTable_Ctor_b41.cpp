// Unit 27 (tools/tu_map.py, no name hint) and others: the constructor of a table of 11 buckets,
// one copy per unit: a base::global::CRntVector of bucket pointers (step 10, the given flags, the given
// allocator or the default one) followed by a word -1, a cleared pointer, the allocator again (asked
// for a second time when none was given), the flags and the pair (0, 1); the bucket array is then
// resized to 11 cleared buckets (grown element by element; the copy loop counts in 32 bits beside a
// 64-bit index).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPointers_71002f75ac.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkBucketTable_b41a1;

// Signatures as other files already declare them (src/base/UnkResFactoryRegistry.cpp,
// src/game/CMinimapManager.cpp, src/game_s7/fn_7100d92158.cpp); the table is the first parameter.
#define UNK_BUCKET_TABLE_B41A1(addr, Self, Alloc)                                    \
    void fn_##addr(Self self, Alloc alloc, u32 flags) {                               \
        new (reinterpret_cast<UnkPointers_71002f75ac*>(self))                         \
            UnkPointers_71002f75ac(static_cast<base::IAllocator*>(alloc), flags);   \
    }

UNK_BUCKET_TABLE_B41A1(71000204d4, u64*, void*)
UNK_BUCKET_TABLE_B41A1(7100021230, u64*, void*)
UNK_BUCKET_TABLE_B41A1(7100021f84, u64*, void*)
UNK_BUCKET_TABLE_B41A1(71000e98a0, UnkBucketTable_b41a1*, base::IAllocator*)
UNK_BUCKET_TABLE_B41A1(71002f75ac, void*, void*)
UNK_BUCKET_TABLE_B41A1(7100d93e5c, u64*, void*)
UNK_BUCKET_TABLE_B41A1(7100d94bb0, u64*, void*)
UNK_BUCKET_TABLE_B41A1(7100d95904, u64*, void*)
