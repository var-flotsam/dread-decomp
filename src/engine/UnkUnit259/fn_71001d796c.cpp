// Unit 259 of tools/tu_map.py (0x71001c6960-0x71001d948c, no reflected class)'s copy of the block pool's creation (base/UnkBlockArrayPool.h), with blocks of 0x3d0 bytes.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkBlockArrayPool.h"

void CreateBlockArrayPoolOf0x3d0ByteBlocks(UnkBlockArrayPool* self, u64 n, u32 flags, base::IAllocator* allocator) {
    UnkBlockArrayPoolCreate<0x3d0>(self, n, flags, allocator);
}
