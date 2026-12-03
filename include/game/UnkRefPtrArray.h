#pragma once

// A growable array of counted references (base::global::CRntVector's layout), as the four reserves of
// src/game/GUI/CCustomMarkersDialog/fn_7100afe1d0.cpp see it. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

// A counted reference: copying takes a reference, dropping the last one calls vf_0x10.
struct UnkRefPtr {
    UnkRefObject* ptr = nullptr;

    UnkRefPtr() = default;
    UnkRefPtr(const UnkRefPtr& other) { *this = other; }
    UnkRefPtr& operator=(const UnkRefPtr& other) {
        UnkRefObject* p = other.ptr;
        if (p)
            ++p->ref_count;
        if (UnkRefObject* old = ptr) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        ptr = p;
        return *this;
    }
    ~UnkRefPtr() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkRefPtrArray {
    UnkRefPtr* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};
static_assert(sizeof(UnkRefPtrArray) == 0x28, "UnkRefPtrArray layout");
