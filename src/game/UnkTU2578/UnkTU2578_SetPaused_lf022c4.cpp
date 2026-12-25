// Unit 2578 (no reflected class): the sound-id manager's pause (fn_7100f022c4, called by the controller applet). Pausing
// pauses each playing instance (fn_710021f950) not paused already or in state 7 and keeps it in the paused list at
// +0xe0; resuming resumes each paused one (fn_710021fa20) and empties the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkLinkedList.h"
#include "game/UnkSoundIdListNode.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU324.h"
#include "types.h"

u32 fn_710021fa20(UnkMedia324* self);

static inline void AddRef(UnkSoundIdInstance* p) {
    __atomic_fetch_add(&p->ref_count, 1, __ATOMIC_SEQ_CST);
}

static inline void Release(UnkSoundIdInstance* p) {
    __atomic_fetch_sub(&p->ref_count, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&p->ref_count, __ATOMIC_SEQ_CST) == 0)
        p->vf_0x10();
}

// A counted reference to an instance that can be reassigned.
struct UnkSoundIdHandle_lf022c4 {
    UnkSoundIdInstance* ptr;

    UnkSoundIdHandle_lf022c4() : ptr(nullptr) {}
    explicit UnkSoundIdHandle_lf022c4(UnkSoundIdInstance* p) : ptr(p) {
        if (ptr)
            AddRef(ptr);
    }
    UnkSoundIdHandle_lf022c4(const UnkSoundIdRef& other) : ptr(nullptr) { Assign(other.ptr); }
    void Assign(UnkSoundIdInstance* p) {
        if (ptr != p) {
            if (p)
                AddRef(p);
            if (ptr)
                Release(ptr);
            ptr = p;
        }
    }
    UnkSoundIdHandle_lf022c4& operator=(UnkSoundIdInstance* p) {
        if (p)
            AddRef(p);
        if (ptr)
            Release(ptr);
        ptr = p;
        return *this;
    }
    ~UnkSoundIdHandle_lf022c4() {
        if (ptr)
            Release(ptr);
    }
};

struct UnkPausedNode_lf022c4 {
    UnkSoundIdHandle_lf022c4 ref;
    UnkPausedNode_lf022c4* next;

    explicit UnkPausedNode_lf022c4(UnkSoundIdInstance* instance) {
        ref = instance;
        next = nullptr;
    }
};

struct UnkPausedList_lf022c4 : base::UnkLinkedList<UnkPausedNode_lf022c4> {
    // The position of `instance` in the list, or -1.
    s32 IndexOf(const UnkSoundIdInstance* instance) const {
        u32 i = 0;
        for (UnkPausedNode_lf022c4* n = head; n; n = n->next, ++i)
            if (n->ref.ptr == instance)
                return (s32)i;
        return -1;
    }

    void Add(UnkSoundIdInstance* instance) {
        void* mem = allocator->Allocate(sizeof(UnkPausedNode_lf022c4), 8, flags);
        if (mem)
            PushBack(new (mem) UnkPausedNode_lf022c4(instance));
    }
};

struct UnkSoundIds_lf022c4 {
    u8 pad_0x0[0x80];
    base::UnkLinkedList<UnkSoundIdListNode> field_0x80;
    u8 pad_0xa8[0x38];
    UnkPausedList_lf022c4 paused;  // 0xe0
};
static_assert(__builtin_offsetof(UnkSoundIds_lf022c4, paused) == 0xe0, "");

void fn_7100f022c4(UnkStruct_0x128* manager, bool paused) {
    UnkSoundIds_lf022c4* self = reinterpret_cast<UnkSoundIds_lf022c4*>(manager);
    if (paused) {
        UnkSoundIdListNode* n = self->field_0x80.head;
        while (n) {
            UnkSoundIdHandle_lf022c4 ref(n->ref);
            if (self->paused.IndexOf(ref.ptr) >= 0) {
                n = n->next;
                continue;
            }
            if (ref.ptr->state != 7) {
                fn_710021f950(reinterpret_cast<UnkMedia324*>(ref.ptr));
                self->paused.Add(ref.ptr);
            }
            n = n->next;
        }
    } else {
        UnkPausedNode_lf022c4* n = self->paused.head;
        while (n) {
            UnkSoundIdHandle_lf022c4 ref(n->ref.ptr);
            fn_710021fa20(reinterpret_cast<UnkMedia324*>(ref.ptr));
            n = n->next;
        }
        self->paused.ClearDestroying();
    }
}
