// Unit 2178: removes a weak handle from a handler list. While the list is being walked, a removal cancels
// a pending add of the same object or is queued instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CCollisionComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A counted reference to a weak handle, as the list holds them.
struct UnkHandleRef_lc77fec {
    WeakHandle* handle = nullptr;

    UnkHandleRef_lc77fec() = default;
    UnkHandleRef_lc77fec(const UnkHandleRef_lc77fec& other) { *this = other; }
    ~UnkHandleRef_lc77fec() {
        Release();
    }
    UnkHandleRef_lc77fec& operator=(const UnkHandleRef_lc77fec& other) {
        if (WeakHandle* p = other.handle) {
            ++p->ref_count;
            Release();
            handle = p;
        }
        return *this;
    }
    void Release() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
};

using UnkHandleVector_lc77fec = base::global::CRntVector<UnkHandleRef_lc77fec>;

// Grows the array to hold at least `capacity` handles.

struct UnkHandlerList_lc77fec {
    u8 unk_0x0[0x10];
    UnkHandleVector_lc77fec handlers;        // 0x10
    bool iterating;                          // 0x38
    UnkHandleVector_lc77fec pendingAdds;     // 0x40
    UnkHandleVector_lc77fec pendingRemoves;  // 0x68
};

static inline void Append(UnkHandleVector_lc77fec* v, const UnkHandleRef_lc77fec& ref) {
    u32 n = v->count;
    u32 new_capacity = v->capacity;
    if (new_capacity <= n && v->step != 0)
        new_capacity = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_7100864cec(reinterpret_cast<base::global::CRntVector<WeakHandle*>*>(v), new_capacity);
    new (&v->data[v->count]) UnkHandleRef_lc77fec(ref);
    ++v->count;
}

static inline UnkHandleRef_lc77fec* Find(UnkHandleVector_lc77fec* v, const UnkHandleRef_lc77fec& ref) {
    for (u32 i = 0; i < v->count; ++i) {
        if (v->data[i].Target() == ref.Target())
            return &v->data[i];
    }
    return v->end();
}

static inline void EraseAt(UnkHandleVector_lc77fec* v, u32 index) {
    u32 count = v->count;
    if (index < count) {
        --count;
        if (index < count) {
            v->data[index].~UnkHandleRef_lc77fec();
            new (&v->data[index]) UnkHandleRef_lc77fec(v->data[count]);
        }
        if (v->count > count) {
            for (u64 i = count; i < v->count; ++i)
                v->data[i].~UnkHandleRef_lc77fec();
        }
        v->count = count;
    }
}

void fn_7100c783f8(void* self, WeakHandle** handle) {
    const UnkHandleRef_lc77fec& ref = *reinterpret_cast<const UnkHandleRef_lc77fec*>(handle);
    UnkHandlerList_lc77fec* list = static_cast<UnkHandlerList_lc77fec*>(self);
    if (list->iterating) {
        UnkHandleRef_lc77fec* it = Find(&list->pendingAdds, ref);
        if (it != list->pendingAdds.end())
            EraseAt(&list->pendingAdds, it - list->pendingAdds.data);
        else
            Append(&list->pendingRemoves, ref);
    } else {
        UnkHandleRef_lc77fec* it = Find(&list->handlers, ref);
        if (it != list->handlers.end())
            EraseAt(&list->handlers, it - list->handlers.data);
    }
}
