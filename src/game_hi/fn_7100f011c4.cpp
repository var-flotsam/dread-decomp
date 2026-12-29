// The video manager stops an id: drops its entries from two keyed lists (notifying each entry's object
// first and hiding two items for flagged ids), then forwards the id to fn_7100f00f4c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkKeyRefNodeOf.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU324.h"
#include "types.h"
#include "base/UnkLinkedList.h"

struct UnkRefObj_7100f011c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

static inline void RefAdd(UnkRefObj_7100f011c4* o) { __atomic_fetch_add(&o->ref_count, 1, __ATOMIC_SEQ_CST); }
static inline void RefRelease(UnkRefObj_7100f011c4* o) {
    __atomic_fetch_sub(&o->ref_count, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&o->ref_count, __ATOMIC_SEQ_CST) == 0)
        o->vf_0x10();
}

struct UnkRef_7100f011c4 {
    UnkRefObj_7100f011c4* ptr;
    UnkRef_7100f011c4(const UnkRef_7100f011c4& o) : ptr(o.ptr) {
        if (ptr)
            RefAdd(ptr);
    }
    ~UnkRef_7100f011c4() {
        if (ptr)
            RefRelease(ptr);
    }
};

struct UnkList : base::UnkLinkedList<UnkKeyRefNodeOf<UnkRef_7100f011c4>> {
    UnkKeyRefNodeOf<UnkRef_7100f011c4>* Find(u32 key) {
        for (UnkKeyRefNodeOf<UnkRef_7100f011c4>* n = head; n; n = n->next)
            if (n->key == key)
                return n;
        return nullptr;
    }
};

struct UnkHashNode_f011c4 {
    u32 key;
    u8 pad_0x4[0x14];
    bool field_0x18;
    u8 pad_0x19[0x17];
    UnkHashNode_f011c4* next;
};

// An object holding a scene item at +0x18 (hidden for videos shown full screen).
struct UnkItemHolder {
    u8 pad_0x0[0x18];
    UnkToggle item;
};

struct UnkVideoManager_f011c4 {
    u8 pad_0x0[0x10];
    UnkHashNode_f011c4** buckets;
    u32 field_0x18;
    u32 bucket_count;
    u8 pad_0x20[0x60];
    UnkList field_0x80;
    u8 pad_0xa8[0x8];
    UnkList field_0xb0;
    u8 pad_0xd8[0x30];
    UnkItemHolder* field_0x108;
    UnkItemHolder* field_0x110;
    u8 pad_0x118[0x9];
    bool field_0x121;

    UnkHashNode_f011c4* Get(u32 key) {
        u32 i = key % bucket_count;
        UnkHashNode_f011c4* n = buckets[i];
        while (n->key != key)
            n = n->next;
        return n;
    }
};

void fn_7100f011c4(UnkVideoManager* manager, u32 id) {
    auto* self = reinterpret_cast<UnkVideoManager_f011c4*>(manager);
    if (self->field_0x121)
        return;
    if (UnkKeyRefNodeOf<UnkRef_7100f011c4>* n = self->field_0x80.Find(id)) {
        UnkRef_7100f011c4 ref = n->ref;
        fn_710021fafc(ref.ptr);
        if (self->Get(n->key)->field_0x18) {
            fn_710020ac34(&self->field_0x108->item, false);
            fn_710020ac34(&self->field_0x110->item, false);
        }
        self->field_0x80.Remove(n);
    }
    if (UnkKeyRefNodeOf<UnkRef_7100f011c4>* n = self->field_0xb0.Find(id)) {
        UnkRef_7100f011c4 ref = n->ref;
        fn_710021fafc(ref.ptr);
        self->field_0xb0.Remove(n);
    }
    fn_7100f00f4c(manager, id, true);
}
