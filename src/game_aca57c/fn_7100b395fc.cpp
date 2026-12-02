// Destructors of a small class family: the base (vtable 0x7101a9c8e0) holds a string at 0x28 and
// a name holder at 0x70 (a string cleaned up out of line by fn_710007ed40 before it is
// destroyed). One derived class (0x7101a9ca40) adds a string id at 0xf8, another (0x7101a9cb48)
// a reference-counted pointer at 0xf0, and two classes derived from that (0x7101a9c938 and
// 0x7101a9c888) a string id at 0xf8.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkTU1689.h"
#include "types.h"

using base::global::CRntString;
using base::global::StringPoolEntry;
using base::global::StringPool;

extern void* g_unk_7101a9c938[];

struct UnkRefObject_b395fc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

struct UnkRefPtr_b395fc {
    UnkRefObject_b395fc* ptr;

    ~UnkRefPtr_b395fc() {
        if (UnkRefObject_b395fc* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkNameHolder {
    CRntString name;

    ~UnkNameHolder() { CRntString_Clear(&name); }
};

static inline void SetVtable(void* self, void** vtable) {
    *reinterpret_cast<void***>(self) = vtable + 2;
}

// (The root's string is destroyed last.)
struct UnkNamedRoot {
    void** vtable;
    u64 field_0x8[4];
    CRntString name;
    u64 field_0x58[3];
};

struct UnkNamedBase_b395fc : UnkNamedRoot {
    UnkNameHolder holder;
    u64 field_0xa0[10];

    ~UnkNamedBase_b395fc() { SetVtable(this, g_unk_7101a9c8e0); }
};

struct UnkNamedWithId : UnkNamedBase_b395fc {
    u64 field_0xf0;
    UnkStrIdTwoStep id;

    ~UnkNamedWithId() { SetVtable(this, g_unk_7101a9ca40); }
};

struct UnkNamedWithRef : UnkNamedBase_b395fc {
    UnkRefPtr_b395fc ref;

    ~UnkNamedWithRef() { SetVtable(this, g_unk_7101a9cb48); }
};

// The two classes with the pointer and a string id: the same members, each its own vtable.
template <void** Vtable>
struct UnkNamedWithRefIdT : UnkNamedWithRef {
    UnkStrIdTwoStep id;

    inline ~UnkNamedWithRefIdT() { SetVtable(this, Vtable); }
};
using UnkNamedWithRefId = UnkNamedWithRefIdT<g_unk_7101a9c938>;
using UnkNamedWithRefId2 = UnkNamedWithRefIdT<g_unk_7101a9c888>;

// NON_MATCHING(functional): Operations differ from the original (the base's vtable store post-increments to the string at 0x28 instead of the holder at 0x70, so the two addresses are formed the other way round); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b395fc(UnkNamedBase_b395fc* self) { self->~UnkNamedBase_b395fc(); }
// NON_MATCHING(functional): Operations differ from the original (as fn_7100b395fc); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b3955c(UnkNamedWithId* self) { self->~UnkNamedWithId(); }
// NON_MATCHING(functional): Operations differ from the original (as fn_7100b395fc); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b47eb8(UnkNamedWithRef* self) { self->~UnkNamedWithRef(); }
// NON_MATCHING(functional): Operations differ from the original (as fn_7100b395fc); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b39640(UnkNamedWithRefId* self) { self->~UnkNamedWithRefId(); }
// NON_MATCHING(functional): Operations differ from the original (as fn_7100b395fc); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b39714(UnkNamedWithRefId2* self) { self->~UnkNamedWithRefId2(); }

// Deleting destructors of the base (four copies).
// NON_MATCHING(functional): Operations differ from the original (as fn_7100b395fc, and the deleted pointer takes a third register); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b4797c(UnkNamedBase_b395fc* self) {
    self->~UnkNamedBase_b395fc();
    operator delete(self);
}
// NON_MATCHING(functional): Operations differ from the original (as fn_7100b4797c); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b479ec(UnkNamedBase_b395fc* self) {
    self->~UnkNamedBase_b395fc();
    operator delete(self);
}
// NON_MATCHING(functional): Operations differ from the original (as fn_7100b4797c); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b47a38(UnkNamedBase_b395fc* self) {
    self->~UnkNamedBase_b395fc();
    operator delete(self);
}
// NON_MATCHING(functional): Operations differ from the original (as fn_7100b4797c); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b47b2c(UnkNamedBase_b395fc* self) {
    self->~UnkNamedBase_b395fc();
    operator delete(self);
}
// NON_MATCHING(functional): Operations differ from the original (as fn_7100b3955c, deleting); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100b47a84(UnkNamedWithId* self) {
    self->~UnkNamedWithId();
    operator delete(self);
}
