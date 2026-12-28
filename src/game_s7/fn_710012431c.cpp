// Copies of fn_7100124344 (src/compiler_id/fn_7100124344.cpp), which the binary
// repeats at other addresses: fn_710012431c.
// Resolve a 32-bit handle to a 0x48-byte pool slot; the slot index lives in
// bits 16..30 of the handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPool_0x48.h"
#include "game/UnkTU109.h"
#include "types.h"

UnkStruct_0x48* ResolveHandleToPoolSlot(UnkPool_0x48* pool, u32 handle) {
    u32 index = (handle >> 16) & 0x7fff;
    if (index < pool->count)
        return &pool->slots[index];
    return nullptr;
}

