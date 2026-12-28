// The video manager unregisters an id: unless forced, a locked id is refused; otherwise any running entries
// for it are stopped (fn_7100f011c4) and its registration node is removed. Returns false if not found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU324.h"
#include "game/UnkTU58.h"
#include "types.h"
#include "base/UnkLinkedList.h"

struct UnkRefObj_7100f00f4c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
    u8 pad_0xc[0x20];
    u32 field_0x2c;
};

static inline void RefAdd(UnkRefObj_7100f00f4c* o) { __atomic_fetch_add(&o->ref_count, 1, __ATOMIC_SEQ_CST); }
static inline void RefRelease(UnkRefObj_7100f00f4c* o) {
    __atomic_fetch_sub(&o->ref_count, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&o->ref_count, __ATOMIC_SEQ_CST) == 0)
        o->vf_0x10();
}

struct UnkRef_7100f00f4c {
    UnkRefObj_7100f00f4c* ptr;
    UnkRef_7100f00f4c(const UnkRef_7100f00f4c& o) : ptr(o.ptr) {
        if (ptr)
            RefAdd(ptr);
    }
    ~UnkRef_7100f00f4c() {
        if (ptr)
            RefRelease(ptr);
    }
};

struct UnkListNode_7100f00f4c {
    u32 key;
    UnkRef_7100f00f4c ref;
    UnkListNode_7100f00f4c* next;
};

struct UnkList_7100f00f4c : base::UnkLinkedList<UnkListNode_7100f00f4c> {
    UnkListNode_7100f00f4c* Find(u32 key) {
        for (UnkListNode_7100f00f4c* n = head; n; n = n->next)
            if (n->key == key)
                return n;
        return nullptr;
    }
};

struct UnkHashNode_f00f4c {
    u32 key;
    u8 pad_0x4[0x17];
    bool field_0x1b;
    u8 pad_0x1c[0x14];
    UnkHashNode_f00f4c* next;
};

struct UnkVideoManager_f00f4c {
    u8 pad_0x0[0x10];
    UnkHashNode_f00f4c** buckets;
    u32 field_0x18;
    u32 bucket_count;
    u8 pad_0x20[0x30];
    UnkList_7100f00f4c field_0x50;
    u8 pad_0x78[0x8];
    UnkList_7100f00f4c field_0x80;
    u8 pad_0xa8[0x8];
    UnkList_7100f00f4c field_0xb0;

    UnkHashNode_f00f4c* Find(u32 key) {
        if (field_0x18 == 0)
            return nullptr;
        u32 i = key % bucket_count;
        UnkHashNode_f00f4c** bucket = &buckets[i];
        if (!bucket)
            return nullptr;
        for (UnkHashNode_f00f4c* n = *bucket; n; n = n->next)
            if (n->key == key)
                return n;
        return nullptr;
    }

    bool IsActive(u32 id) {
        UnkListNode_7100f00f4c* n = field_0x80.Find(id);
        if (!n)
            return false;
        UnkRef_7100f00f4c ref = n->ref;
        u32 state = ref.ptr->field_0x2c;
        return state != 0xa && state != 0xc;
    }
};

bool fn_7100f00f4c(UnkVideoManager* manager, u32 id, bool force) {
    auto* self = reinterpret_cast<UnkVideoManager_f00f4c*>(manager);
    if (!force) {
        UnkHashNode_f00f4c* h = self->Find(id);
        if (h && h->field_0x1b) {
            fn_71000810b0(0x10);
            return true;
        }
    }
    if (!self->field_0x50.Find(id))
        return true;
    if (self->IsActive(id) || self->field_0xb0.Find(id))
        fn_7100f011c4(manager, id);
    if (UnkListNode_7100f00f4c* n = self->field_0x50.Find(id)) {
        fn_710021ea60(n->ref.ptr);
        self->field_0x50.Remove(n);
        return true;
    }
    return false;
}
