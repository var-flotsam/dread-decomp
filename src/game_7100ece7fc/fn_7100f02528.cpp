// Destructors (complete and deleting) of two objects that each hold a list of reference nodes
// (keyed in the first, as in fn_7100f00af4's list): restore the vtable, release each node's
// reference and free the node through the list's allocator, then empty the list (the deleting
// ones then free the object).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2578.h"
#include "types.h"

struct UnkRefObj_f02528 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

static inline void RefRelease(UnkRefObj_f02528* o) {
    __atomic_fetch_sub(&o->ref_count, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&o->ref_count, __ATOMIC_SEQ_CST) == 0)
        o->vf_0x10();
}

struct UnkRef_f02528 {
    UnkRefObj_f02528* ptr;
    ~UnkRef_f02528() {
        if (ptr)
            RefRelease(ptr);
    }
};

struct UnkKeyRefNode {
    u32 key;
    UnkRef_f02528 ref;
    UnkKeyRefNode* next;
};

struct UnkRefNode {
    UnkRef_f02528 ref;
    UnkRefNode* next;
};

template <void** Vtable, class Node>
struct UnkRefListOwner_7100f02528 : base::UnkVtableList<Node> {
    ~UnkRefListOwner_7100f02528() {
        this->vtable = &Vtable[2];
        this->ClearDestroying();
    }
};

void fn_7100f02528(UnkRefListOwner_7100f02528<g_unk_7101caa208, UnkKeyRefNode>& self) {
    delete &self;
}

void fn_7100f025c0(UnkRefListOwner_7100f02528<g_unk_7101caa228, UnkRefNode>& self) {
    delete &self;
}

void fn_7100ef36ec(UnkRefListOwner_7100f02528<g_unk_7101caa208, UnkKeyRefNode>& self) {
    self.~UnkRefListOwner_7100f02528();
}

void fn_7100ef364c(UnkRefListOwner_7100f02528<g_unk_7101caa228, UnkRefNode>& self) {
    self.~UnkRefListOwner_7100f02528();
}
