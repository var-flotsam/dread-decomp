// Resolve a 32-bit handle to a 0x48-byte pool slot; the slot index lives in
// bits 16..30 of the handle.
#include "game/UnkPool_0x48.h"
#include "types.h"

struct UnkStruct_0xc;
struct UnkStruct_0x48 {
    UnkStruct_0xc* entries;
    u8 pad_0x8[0x40];
};

UnkStruct_0x48* fn_7100124344(UnkPool_0x48* pool, u32 handle) {
    u32 index = (handle >> 16) & 0x7fff;
    if (index < pool->count)
        return &pool->slots[index];
    return nullptr;
}
