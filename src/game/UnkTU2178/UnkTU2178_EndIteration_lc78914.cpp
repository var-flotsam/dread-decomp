// Unit 2178: ends one walk over a handler list. When the last nested walk ends, the removals and the additions
// queued meanwhile are applied and both queues are emptied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkShapeGroup_ld47a40;

void fn_7100c77fec(void* self, WeakHandle** ref);
void fn_7100c783f8(void* self, WeakHandle** ref);

struct UnkHeldHandle {
    WeakHandle* ptr;

    explicit UnkHeldHandle(WeakHandle* p) : ptr(p) {
        if (p)
            ++p->ref_count;
    }
    ~UnkHeldHandle() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkWeakTarget* Get() const { return ptr ? ptr->target : nullptr; }
};

using UnkHandleVector_lc78914 = base::global::CRntVector<WeakHandle*>;

struct UnkHandlerList_lc78914 {
    u8 pad_0x0[0x10];
    UnkHandleVector_lc78914 handlers;        // 0x10
    bool iterating;                          // 0x38
    s32 iteration_depth;                     // 0x3c
    UnkHandleVector_lc78914 pending_adds;     // 0x40
    UnkHandleVector_lc78914 pending_removes;  // 0x68
};
static_assert(__builtin_offsetof(UnkHandlerList_lc78914, iteration_depth) == 0x3c, "layout");
static_assert(__builtin_offsetof(UnkHandlerList_lc78914, pending_removes) == 0x68, "layout");

static inline void ReleaseAll(UnkHandleVector_lc78914* v) {
    for (u64 i = 0; i < v->count; ++i) {
        if (WeakHandle* p = v->data[i]) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    v->count = 0;
}

void fn_7100c78914(UnkShapeGroup_ld47a40* group) {
    UnkHandlerList_lc78914* self = reinterpret_cast<UnkHandlerList_lc78914*>(group);
    if (self->iteration_depth-- > 1)
        return;
    self->iteration_depth = 0;
    self->iterating = false;

    // The handle is held twice for each call: by the loop and by the argument.
    WeakHandle* removed;
    for (WeakHandle* handle : self->pending_removes) {
        UnkHeldHandle held(handle);
        UnkHeldHandle argument(held.ptr);
        removed = argument.ptr;
        fn_7100c783f8(self, &removed);
    }
    ReleaseAll(&self->pending_removes);

    WeakHandle* added;
    for (WeakHandle* handle : self->pending_adds) {
        UnkHeldHandle held(handle);
        UnkHeldHandle argument(held.ptr);
        added = argument.ptr;
        fn_7100c77fec(self, &added);
    }
    ReleaseAll(&self->pending_adds);
}
