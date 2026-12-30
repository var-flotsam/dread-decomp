#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRefObj_b0188 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
};

static inline void Release(UnkRefObj_b0188* o) {
    __atomic_fetch_sub(&o->ref_count, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&o->ref_count, __ATOMIC_SEQ_CST) == 0)
        o->vf_0x10();
}

struct UnkRefPtr_b0188 {
    UnkRefObj_b0188* ref;

    UnkRefPtr_b0188(UnkRefPtr_b0188&& o) {
        ref = nullptr;
        if (UnkRefObj_b0188* p = o.ref) {
            __atomic_fetch_add(&p->ref_count, 1, __ATOMIC_SEQ_CST);
            if (UnkRefObj_b0188* old = ref)
                Release(old);
            ref = p;
        }
    }
    ~UnkRefPtr_b0188() {
        if (UnkRefObj_b0188* p = ref)
            Release(p);
    }
};
