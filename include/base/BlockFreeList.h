// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// The free list of a block pool (base/BlockPool.h): `count` blocks of `elem` bytes in one buffer of
// `size` bytes. A free block's first word holds the index of the next free block; `first_free` is the
// index of the first one, and equals `count` when every block is in use. BlockFreeList_Init sets the
// list up over a buffer (each block pointing at the one after it), BlockFreeList_Pop takes the first
// free block and BlockFreeList_Push returns one. The functions are in the default allocator's unit.
// The game has no RTTI and no string names the type: its name, its members' and its functions' are
// inferred from that use.

#include "types.h"

struct BlockFreeList {
    u64 size;        // the buffer's size in bytes
    u64 elem;        // a block's size in bytes
    u64 first_free;  // the index of the first free block; `count` when none is free
    u64 count;       // the number of blocks
    void* buffer;
};

void BlockFreeList_Construct(BlockFreeList* list);  // every word zero
void BlockFreeList_Reset(BlockFreeList* list);      // every word zero again (its owner frees the buffer)
void BlockFreeList_Init(BlockFreeList* list, void* buffer, u64 size, u64 elem);  // over a buffer
// The block pool's vtable (the pool object: base/BlockPool.h). The address point is `+ 0x10`.
extern char g_block_pool_vtable[];
// The vtables of a list of nodes over such a pool: its base part's and the derived part's (the
// destructor fn_71000fc7cc, src/game_s1/fn_71000fc7cc.cpp; the tunables reader's token list,
// src/base/UnkTunableRegistry.cpp). The address point is `+ 2`.
extern void* g_unk_7101a1bcf0[];
extern void* g_unk_7101a1bcd0[];
