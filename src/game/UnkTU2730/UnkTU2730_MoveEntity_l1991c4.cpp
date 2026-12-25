// Unit 2730: takes an entity out of the pending list of weak handles and, unless the tracked list has it,
// adds it back to the pending list in some cutscene states and to the tracked one otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkLinkedList.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2730.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkHandleNode_l1991c4 {
    WeakHandle* handle;
    UnkHandleNode_l1991c4* next;

    explicit UnkHandleNode_l1991c4(WeakHandle* h) : handle(nullptr) {
        AssignRef(&handle, h);
        next = nullptr;
    }
    ~UnkHandleNode_l1991c4() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

// A counted reference held while it is in use.
struct UnkHandleRef_l1991c4 {
    WeakHandle* p;

    explicit UnkHandleRef_l1991c4(WeakHandle* handle) : p(handle) {
        if (p)
            ++p->ref_count;
    }
    ~UnkHandleRef_l1991c4() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// A singly linked list of weak handles whose nodes come from its allocator.
struct UnkHandleList_l1991c4 {
    void* vtable;
    base::UnkLinkedList<UnkHandleNode_l1991c4> list;  // 0x8

    UnkHandleNode_l1991c4* Find(const UnkWeakTarget* target) const {
        for (UnkHandleNode_l1991c4* node = list.head; node; node = node->next)
            if (node->handle && node->handle->target == target)
                return node;
        return nullptr;
    }

    void PushBack(const UnkHandleRef_l1991c4& handle) {
        void* mem = list.allocator->Allocate(sizeof(UnkHandleNode_l1991c4), 8, list.flags);
        if (mem)
            list.PushBack(new (mem) UnkHandleNode_l1991c4(handle.p));
    }
};
static_assert(sizeof(UnkHandleList_l1991c4) == 0x30, "layout");

struct UnkCutsceneState_l1991c4 {
    u8 pad_0x0[0x4b0];
    u32 state;  // 0x4b0
};

struct UnkCutsceneManager_l1991c4 {
    u8 pad_0x0[0x58];
    UnkCutsceneState_l1991c4* current;  // 0x58
    UnkHandleList_l1991c4 tracked;      // 0x60
    UnkHandleList_l1991c4 pending;      // 0x90
};

// Whether the state keeps new entities pending.
static inline bool KeepsPending(const UnkCutsceneState_l1991c4* current) {
    switch (current->state) {
    case 2:
    case 3:
    case 6:
        return true;
    default:
        return false;
    }
}

void fn_71011991c4(void* gui, base::reflection::ReflectedObject* entity) {
    UnkCutsceneManager_l1991c4* self = static_cast<UnkCutsceneManager_l1991c4*>(gui);
    UnkWeakTarget* target = reinterpret_cast<UnkWeakTarget*>(entity);
    if (UnkHandleNode_l1991c4* node = self->pending.Find(target))
        self->pending.list.Remove(node);
    if (self->tracked.Find(target))
        return;
    if (self->current && KeepsPending(self->current)) {
        if (self->pending.Find(target))
            return;
        UnkHandleRef_l1991c4 handle(fn_7100d78378(target));
        self->pending.PushBack(handle);
    } else {
        UnkHandleRef_l1991c4 handle(fn_7100d78378(target));
        self->tracked.PushBack(handle);
    }
}
