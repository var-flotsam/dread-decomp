// Two-level handle lookup: bits 16..30 select a 0x48-byte slot, the low 16 bits
// select a 12-byte entry in that slot's array; returns the entry's third word.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPool_0x48.h"
#include "types.h"

// NON_MATCHING(minor): same instructions, different scheduling and register assignment.
u32 fn_71001243ac(UnkPool_0x48* pool, u32 handle) {
    u32 slot = (handle >> 16) & 0x7fff;
    u32 entry = handle & 0xffff;
    return pool->slots[slot].entries[entry].field_0x8;
}
