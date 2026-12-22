// CCharClassFrozenAsPlatformComponent unit: refills a pooled list of strings with the pieces of `text` split at
// `delimiter`. Names and layouts are placeholders.
#include <string.h>

#include "base/BlockPool.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkStrIdSplit.h"
#include "types.h"

struct UnkStringNode_l7fcdf4 {
    base::global::CRntString string;  // 0x0
    void* pool_vtable;                // 0x30
    u8 pad_0x38[0x80];
    u64 field_0xb8;
    u32 field_0xc0;
    UnkStringNode_l7fcdf4* next;  // 0xc8
};
static_assert(sizeof(UnkStringNode_l7fcdf4) == 0xd0, "node size");

// The list's block pool.
static inline base::BlockPool* PoolOf(UnkStrPieceList* list) {
    return reinterpret_cast<base::BlockPool*>(&list->pool_vtable);
}

// CLEANUP(steering): an empty barrier: the block list's address formed again after the allocation
void fn_71007fcdf4(const char* text, const char* delimiter, UnkStrPieceList* list) {
    UnkStrPiece* old = list->head;
    while (old) {
        UnkStrPiece* next = old->next;
        auto* string = reinterpret_cast<base::global::CRntString*>(old->text);
        CRntString_Clear(string);
        CRntString_Destroy(string);
        list->allocator->Free(old);
        old = next;
    }
    list->count = 0;
    list->head = nullptr;
    list->tail = nullptr;

    size_t text_length = strlen(text);
    size_t delimiter_length = strlen(delimiter);

    u32 pieces = 0;
    for (const char* p = text; p;) {
        const char* hit = strstr(p, delimiter);
        ++pieces;
        p = hit ? hit + (delimiter_length & 0xffffffff) : nullptr;
    }

    if (PoolOf(list)->blocks.size / sizeof(UnkStringNode_l7fcdf4) < pieces) {
        base::IAllocator* parent = list->pool_parent;
        base::IAllocator* current = list->allocator;
        u32 flags = list->flags;
        void* buffer = list->blocks.buffer;
        base::IAllocator* source = parent ? parent : current;
        if (buffer) {
            BlockFreeList_Reset(&list->blocks);
            list->pool_parent->Free(buffer);
            list->pool_parent = nullptr;
        }
        if (pieces) {
            if (!source)
                source = GetDefaultAllocator();
            list->pool_parent = source;
            u64 size = (u64)pieces * sizeof(UnkStringNode_l7fcdf4);
            void* mem = source->Allocate(size, 8, flags);
            // Forms the pool's address afresh after the allocation, as the original does, rather than keeping it in a
            // register across the call.
            asm("" : "+r"(list));
            BlockFreeList_Init(&list->blocks, mem, size, sizeof(UnkStringNode_l7fcdf4));
        }
        list->allocator = reinterpret_cast<base::IAllocator*>(&list->pool_vtable);
    }

    if ((u32)text_length == 0)
        return;
    u32 consumed = 0;
    do {
        const char* end = strstr(text, delimiter);
        if (!end) {
            u64 rest = strlen(text);
            if (rest == 0)
                return;
            end = text + rest;
        }
        void* mem = list->allocator->Allocate(sizeof(UnkStringNode_l7fcdf4), 8, list->flags);
        UnkStringNode_l7fcdf4* node = static_cast<UnkStringNode_l7fcdf4*>(mem);
        if (node) {
            CRntString_InitWithAllocator(&node->string, reinterpret_cast<base::IAllocator*>(&node->pool_vtable));
            node->pool_vtable = reinterpret_cast<char*>(g_unk_7101a1b750) + 0x10;
            node->field_0xb8 = 0;
            node->field_0xc0 = 0;
            node->next = nullptr;
        }
        UnkStrPiece* piece = reinterpret_cast<UnkStrPiece*>(node);
        if (list->count == 0) {
            list->head = piece;
            list->tail = piece;
            list->count = 1;
        } else {
            list->tail->next = piece;
            piece->next = nullptr;
            list->tail = piece;
            ++list->count;
        }
        u32 length = (u32)(end - text);
        CRntString_AssignPrefix(&node->string, text, length);
        u32 step = length + (u32)delimiter_length;
        consumed += step;
        text += step;
    } while (consumed < (u32)text_length);
}
