#pragma once

// The list of strings that CDeviceNX's directory listing fills (unit 38 of tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "types.h"

struct UnkStrNode_l02e468 {
    base::global::CRntString str;
    UnkStrNode_l02e468* next;  // 0x30

    explicit UnkStrNode_l02e468(const base::global::CRntString& str) : str(str), next(nullptr) {}
};
static_assert(__builtin_offsetof(UnkStrNode_l02e468, next) == 0x30, "layout");

// The list, with its own vtable.
struct UnkStrList_l02e468 : base::UnkVtableList<UnkStrNode_l02e468> {
    UnkStrList_l02e468() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    void Add(const base::global::CRntString& str) {
        void* mem = allocator->Allocate(sizeof(UnkStrNode_l02e468), 8, flags);
        if (mem)
            PushBack(new (mem) UnkStrNode_l02e468(str));
    }
    // Tears the list down given its first node, read before.
    void Destroy(UnkStrNode_l02e468* first) {
        vtable = g_unk_7101a1a070 + 2;
        if (!first)
            return;
        base::IAllocator* nodes_allocator = allocator;
        for (UnkStrNode_l02e468* n = first; n;) {
            UnkStrNode_l02e468* next = n->next;
            n->~UnkStrNode_l02e468();
            nodes_allocator->Free(n);
            n = next;
        }
    }
};

// Lists the directory `path` into `out`: directories when `a`, files when `b`, going down `depth` levels.
u32 fn_710002e6e0(void* table, const base::global::CRntString* path, u32 depth, bool a, bool b, UnkStrList_l02e468* out);
