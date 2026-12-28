#pragma once

// Splitting a text at a delimiter into a pooled list of strings: the list, its nodes and the split itself, which
// several units have a copy of (fn_71002f271c, fn_71009319dc and fn_71000730a0), one per node type. The list has
// the layout of base::global::CPooledList (base/global/CPooledList.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/BlockPool.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "types.h"

// A piece: a string with `Size` bytes of inline storage, whose allocator object (vtable `Vtable`) follows it, and
// the next piece.
template <u32 Size, void** Vtable>
struct UnkTextPiece {
    base::global::CRntString string;  // 0x0
    void** storage_vtable;            // 0x30
    u8 storage[Size];                 // 0x38
    u64 field_tail;                   // after the storage, as in UnkBufferString (src/game_aca57c/UnkBufferString.h)
    u32 field_tail_count;
    UnkTextPiece* next;

    void Init() {
        CRntString_InitWithAllocator(&string, reinterpret_cast<base::IAllocator*>(&storage_vtable));
        storage_vtable = Vtable + 2;
        field_tail = 0;
        field_tail_count = 0;
        next = nullptr;
    }

    void DestroyString() {
        CRntString_Clear(&string);
        CRntString_Destroy(&string);
    }
};

template <class Node>
struct UnkTextPieceList {
    char* vtable;
    u32 count;                    // 0x8
    Node* head;                   // 0x10
    Node* tail;                   // 0x18
    base::IAllocator* allocator;  // 0x20: the pool below, once it has a buffer
    u32 flags;                    // 0x28
    base::BlockPool pool;         // 0x30

    // How many nodes the pool's buffer has room for.
    u64 Capacity() const { return pool.blocks.size / sizeof(Node); }
    void* PoolBuffer() const { return pool.blocks.buffer; }

    void Clear() {
        for (Node* node = head; node;) {
            Node* next = node->next;
            node->DestroyString();
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    // Gives the pool a buffer for `n` nodes when the one it has is too small. The list must be empty.
    void Reserve(u32 n) {
        if (Capacity() >= n)
            return;
        base::IAllocator* own = pool.parent;
        base::IAllocator* current = allocator;
        base::IAllocator* parent = own ? own : current;
        u32 buffer_flags = flags;
        if (void* buffer = PoolBuffer()) {
            BlockFreeList_Reset(&pool.blocks);
            pool.parent->Free(buffer);
            pool.parent = nullptr;
        }
        if (n) {
            if (!parent)
                parent = GetDefaultAllocator();
            pool.parent = parent;
            u64 size = (u64)n * sizeof(Node);
            void* buffer = parent->Allocate(size, 8, buffer_flags);
            BlockFreeList_Init(&pool.blocks, buffer, size, sizeof(Node));
        }
        allocator = &pool;
    }

    // Appends an empty string.
    Node* PushBack() {
        Node* node = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (node)
            node->Init();
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
            ++count;
        }
        return node;
    }
};

// Refills `list` with the pieces of `text` between the places where `delimiter` stands.
template <class Node>
static inline void UnkSplitText(const char* text, const char* delimiter, UnkTextPieceList<Node>* list) {
    list->Clear();

    u32 text_length = strlen(text);
    u32 delimiter_length = strlen(delimiter);

    u32 pieces = 0;
    for (const char* p = text; p;) {
        const char* hit = strstr(p, delimiter);
        ++pieces;
        p = hit ? hit + delimiter_length : nullptr;
    }
    list->Reserve(pieces);

    for (u32 consumed = 0; consumed < text_length;) {
        const char* end = strstr(text, delimiter);
        if (!end) {
            u64 rest = strlen(text);
            if (rest == 0)
                return;
            end = text + rest;
        }
        Node* node = list->PushBack();
        u32 length = end - text;
        CRntString_AssignPrefix(&node->string, text, length);
        u32 step = length + delimiter_length;
        consumed += step;
        text += step;
    }
}
