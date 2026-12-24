// Resolve a 32-bit handle to a 0x48-byte pool slot; the slot index lives in
// bits 16..30 of the handle. Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkPool_0x48.h"
#include "types.h"

UnkStruct_0x48* fn_7100124344(UnkPool_0x48* pool, u32 handle) {
    u32 index = (handle >> 16) & 0x7fff;
    if (index < pool->count)
        return &pool->slots[index];
    return nullptr;
}
