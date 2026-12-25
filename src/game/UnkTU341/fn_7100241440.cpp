// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRcObject {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    union {
        u32 field_0x8;
    };
};

// Local to this unit: unlike the shared UnkRcRef (include/game/UnkRcRef.h), whose copy constructor clears the
// pointer through a memset, this one initialises it in the member list, which is the code the original has.
struct UnkRcRef_l241440 {
    UnkRcObject* ptr;

    UnkRcRef_l241440(const UnkRcRef_l241440& other) : ptr(nullptr) {
        UnkRcObject* o = other.ptr;
        if (o) {
            ++o->field_0x8;
            Release();
            ptr = o;
        }
    }
    ~UnkRcRef_l241440() { Release(); }

    void Release() {
        UnkRcObject* o = ptr;
        if (o && --o->field_0x8 == 0)
            o->vf_0x10();
    }
};

using UnkRcRefVector = base::global::CRntVector<UnkRcRef_l241440>;

// CRntVector::EraseAt as fn_71004bf588 writes it, over reference-counted pointers.
static inline void EraseAt(UnkRcRefVector* self, u32 index) {
    if (index < self->count) {
        u64 i = index;
        self->data[i].~UnkRcRef_l241440();
        for (; i < (u32)(self->count - 1); ++i) {
            UnkRcRef_l241440* cur = &self->data[i];
            new (cur) UnkRcRef_l241440(cur[1]);
            (&self->data[i])[1].~UnkRcRef_l241440();
        }
        self->count = self->count - 1;
    }
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100241440(UnkRcRefVector* self, const u32* it) {
    UnkRcRef_l241440* base = reinterpret_cast<UnkRcRef_l241440*>(self);
    u64 offset = (u64)*it * sizeof(UnkRcRef_l241440);
    UnkRcRef_l241440* p = reinterpret_cast<UnkRcRef_l241440*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, (u32)(p - base));
}
