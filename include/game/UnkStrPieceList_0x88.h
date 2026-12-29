#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "types.h"

// A piece of a split string: a string with inline storage, and the next piece at +0x88.
struct UnkStrPiece_0x88 {
    u8 text[0x88];  // a base::global::CRntString with its storage
    UnkStrPiece_0x88* next;
};

// The list the pieces are collected in, over a block pool.
struct UnkStrPieceList_0x88 {  // vtable g_unk_7101a838c8
    char* vtable;
    u32 count;
    UnkStrPiece_0x88* head;
    UnkStrPiece_0x88* tail;
    base::IAllocator* allocator;
    u32 flags;
    char* pool_vtable;  // 0x30
    base::IAllocator* pool_parent;
    BlockFreeList blocks;  // 0x40
    u32 field_0x68;
    bool field_0x6c;
};
static_assert(__builtin_offsetof(UnkStrPieceList_0x88, blocks) == 0x40, "UnkStrPieceList_0x88 placeholder layout");
