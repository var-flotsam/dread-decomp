#pragma once

// A region of the navigation mesh generator (unit 365), as its array holds it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "types.h"

struct UnkNodeP_b0228 {
    u8 pad_0x0[0x18];
    UnkNodeP_b0228* next;  // 0x18
};
struct UnkNodeQ_b0228 {
    u8 pad_0x0[0x30];
    UnkNodeQ_b0228* next;  // 0x30
};
struct UnkNodeR_b0228 {
    u8 pad_0x0[8];
    UnkNodeR_b0228* next;  // 0x8
};

struct UnkListP_b0228 {
    void** vtable;
    u32 count = 0;
    UnkNodeP_b0228* head = nullptr;
    UnkNodeP_b0228* tail = nullptr;
    u32 flags = 0x10;
    base::IAllocator* allocator;
    UnkListP_b0228() : vtable(reinterpret_cast<void**>(g_unk_7101a20f48 + 0x10)), allocator(GetDefaultAllocator()) {}
    ~UnkListP_b0228() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f48 + 0x10);
        for (UnkNodeP_b0228* n = head; n;) {
            UnkNodeP_b0228* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkListQ_b0228 : base::UnkVtableList<UnkNodeQ_b0228> {
    UnkListQ_b0228() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f68 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkListQ_b0228() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f68 + 0x10);
        Clear();
    }
};

struct UnkListR_b0228 : base::UnkVtableList<UnkNodeR_b0228> {
    UnkListR_b0228() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f88 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkListR_b0228() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f88 + 0x10);
        Clear();
    }
};

// The record of the array: moved by the out-of-line constructor fn_71002a9710 (bound by name, as
// base/math/UnkSegment2D.h binds its constructor), destroyed member by member.
struct UnkBigSlot_b0228 {
    UnkPart_l291390 part0;
    u64 field_0x40 = 0;
    UnkListP_b0228 list_p;  // 0x48
    UnkListQ_b0228 list_q;  // 0x78
    UnkPart_l291390 part1;  // 0xa8
    UnkListR_b0228 list_r;  // 0xe8
    UnkPart_l291390 part2;  // 0x118

    UnkBigSlot_b0228() = default;
    UnkBigSlot_b0228(UnkBigSlot_b0228&&) asm("fn_71002a9710");
};
static_assert(sizeof(UnkBigSlot_b0228) == 0x158, "UnkBigSlot_b0228 layout");
