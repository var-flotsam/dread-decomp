// CSluggerAIComponent unit: fn_71006c59d8, another copy of the 11-bucket table constructor (original
// fn_71002f75ac in src/base/UnkUnit27/UnkBucketTable_Ctor_b41.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPointers_71002f75ac.h"
#include "base/global/CRntVector.h"
#include "types.h"

void fn_71006c59d8(void* self, void* alloc, u32 flags) {
    new (reinterpret_cast<UnkPointers_71002f75ac*>(self))
        UnkPointers_71002f75ac(static_cast<base::IAllocator*>(alloc), flags);
}
