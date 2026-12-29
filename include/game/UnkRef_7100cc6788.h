#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What fn_7100f0475c fills (0x48 bytes): a virtual destructor first, a reference count at +0x30.
struct UnkRefCounted_7100f0475c {
    virtual ~UnkRefCounted_7100f0475c();
    u8 pad_0x8[0x28];
    s32 ref_count;  // 0x30
    u8 pad_0x34[0x14];
};
static_assert(sizeof(UnkRefCounted_7100f0475c) == 0x48, "layout");

// A counted reference to one.
struct UnkRef_7100cc6788 {
    UnkRefCounted_7100f0475c* ptr;

    UnkRef_7100cc6788() : ptr(nullptr) {}
    explicit UnkRef_7100cc6788(UnkRefCounted_7100f0475c* p) : ptr(p) {
        if (ptr)
            ++ptr->ref_count;
    }
    UnkRef_7100cc6788& operator=(const UnkRef_7100cc6788& other) {
        if (UnkRefCounted_7100f0475c* p = other.ptr) {
            UnkRefCounted_7100f0475c* old = ptr;
            ptr = p;
            ++p->ref_count;
            if (old && --old->ref_count == 0)
                delete old;
        }
        return *this;
    }
    ~UnkRef_7100cc6788() {
        if (ptr && --ptr->ref_count == 0)
            delete ptr;
    }
};
