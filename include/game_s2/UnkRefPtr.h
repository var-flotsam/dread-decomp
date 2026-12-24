#pragma once

// A counted reference to an UnkRefObject (what fn_710023b580 and others return in memory,
// and the element of the arrays and dictionaries of references): copying takes a reference,
// dropping the last one calls vf_0x10. A copy is an assignment into an empty reference. Names are
// placeholders.
//
// Names, layouts and comments in this file: (checked #1411)
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkRefPtr {
    UnkRefObject* ptr = nullptr;

    UnkRefPtr() = default;
    UnkRefPtr(const UnkRefPtr& other) { *this = other; }

    UnkRefPtr& operator=(const UnkRefPtr& other) {
        UnkRefObject* p = other.ptr;
        if (p != ptr) {
            if (p)
                ++p->ref_count;
            if (UnkRefObject* old = ptr) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            ptr = p;
        }
        return *this;
    }

    ~UnkRefPtr() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};
