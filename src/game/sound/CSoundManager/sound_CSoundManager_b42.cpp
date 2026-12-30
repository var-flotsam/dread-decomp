// sound::CSoundManager unit (tools/tu_map.py, unit 2646): another copy of the 11-bucket table
// constructor of fn_71002f75ac (src/base/UnkUnit27/UnkBucketTable_Ctor_b41.cpp): a base::global::CRntVector of
// bucket pointers (step 10, the given flags, the given or default allocator), a word -1, a cleared
// pointer, the allocator again, the flags and the pair (0, 1), then the buckets resized to 11 cleared
// ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPointers_71002f75ac.h"
#include "base/global/CRntVector.h"
#include "types.h"

void fn_710102849c(void* self, void* alloc, u32 flags) {
    new (reinterpret_cast<UnkPointers_71002f75ac*>(self))
        UnkPointers_71002f75ac(static_cast<base::IAllocator*>(alloc), flags);
}
