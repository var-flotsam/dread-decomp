#pragma once

// A media object of unit 322 (the player's video and sound instances: fn_710021cab8 creates one) and the
// counted reference to it that the player's list and its callers hold. The count is atomic; dropping the
// last reference calls vf_0x10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkMediaObject {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
    u8 pad_0xc[0x14];
    base::global::CStrId field_0x20;
    u8 pad_0x28[0x4];
    u32 field_0x2c;

    void AddRef() { __atomic_fetch_add(&ref_count, 1, __ATOMIC_SEQ_CST); }
    void Release() {
        __atomic_fetch_sub(&ref_count, 1, __ATOMIC_SEQ_CST);
        if (__atomic_load_n(&ref_count, __ATOMIC_SEQ_CST) == 0)
            vf_0x10();
    }
};

struct UnkRef {
    UnkMediaObject* ptr;

    UnkRef() : ptr(nullptr) {}
    UnkRef(const UnkRef& o) : ptr(nullptr) { *this = o; }
    ~UnkRef() {
        if (ptr)
            ptr->Release();
    }
    UnkRef& operator=(const UnkRef& o) {
        UnkMediaObject* p = o.ptr;
        if (ptr != p) {
            if (p)
                p->AddRef();
            if (ptr)
                ptr->Release();
            ptr = p;
        }
        return *this;
    }
};

struct UnkPlayer;
struct UnkStrPair_0x10;

// Creates the media object for a path, shows it and returns the reference.
UnkRef fn_710021cc9c(UnkPlayer* self, const UnkStrPair_0x10* path, u32 a, bool b);
