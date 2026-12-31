// Unit 2178: a list of weak handles that can change while it is walked. Finds, adds and removes the handle of an
// object. While the list is being walked, an add cancels a pending removal of the same object or is queued instead,
// and a removal cancels a pending add or is queued.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CCollisionComponent.h"
#include "game/UnkHandleArrays_7100c77fec.h"
#include "game/UnkHandleRef_lc77fec.h"
#include "game/UnkHeldHandle.h"
#include "game/UnkTU2178.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using UnkHandleVector_lc77fec = base::global::CRntVector<UnkHandleRef_lc77fec>;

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

// The handles of an UnkHandleArrays_7100c77fec, read as held handles.
struct UnkHandleList_c782d0 {
    u8 unk_0x0[0x10];
    const UnkHeldHandle* data;  // 0x10
    u32 count;                  // 0x18
};

static inline bool Contains(const UnkHandleList_c782d0* list, const UnkHeldHandle& handle) {
    const UnkHeldHandle* handles = list->data;
    for (u32 i = 0; i < list->count; ++i) {
        UnkWeakTarget* target = handle.Get();
        if (handles[i].Get() == target)
            return true;
    }
    return false;
}

// Whether the list has a handle of `target`, whose own handle is held for the search.
bool fn_7100c77e78(UnkHandleList_c782d0* self, UnkWeakTarget* target) {
    UnkHeldHandle handle(GetWeakHandle(target));
    return Contains(self, handle);
}

void fn_7100c77fec(void* self, WeakHandle** handle) {
    const UnkHandleRef_lc77fec& ref = *reinterpret_cast<const UnkHandleRef_lc77fec*>(handle);
    UnkHandleArrays_7100c77fec* list = static_cast<UnkHandleArrays_7100c77fec*>(self);
    if (list->iterating) {
        UnkHandleRef_lc77fec* it = Find(&list->pendingRemoves, ref);
        if (it != list->pendingRemoves.end())
            EraseAt(&list->pendingRemoves, it - list->pendingRemoves.data);
        else
            Append(&list->pendingAdds, ref);
    } else {
        Append(&list->handles, ref);
    }
}

// Passes the weak handle of `target` (created on first use) to `Handle`, as a reference held for the call.
template <void (*Handle)(void*, WeakHandle**)>
static inline void PassWeakHandle(void* self, UnkWeakTarget* target) {
    WeakHandle* handle = GetWeakHandle(target);
    {
        WeakHandle* ref = nullptr;
        if (handle) {
            ++handle->ref_count;
            ref = handle;
        }
        Handle(self, &ref);
    }
    if (handle) {
        if (--handle->ref_count == 0)
            handle->vf_0x10();
    }
}

void fn_7100c782d0(void* self, UnkWeakTarget* target) { PassWeakHandle<fn_7100c77fec>(self, target); }

void fn_7100c783f8(void* self, WeakHandle** handle) {
    const UnkHandleRef_lc77fec& ref = *reinterpret_cast<const UnkHandleRef_lc77fec*>(handle);
    UnkHandleArrays_7100c77fec* list = static_cast<UnkHandleArrays_7100c77fec*>(self);
    if (list->iterating) {
        UnkHandleRef_lc77fec* it = Find(&list->pendingAdds, ref);
        if (it != list->pendingAdds.end())
            EraseAt(&list->pendingAdds, it - list->pendingAdds.data);
        else
            Append(&list->pendingRemoves, ref);
    } else {
        UnkHandleRef_lc77fec* it = Find(&list->handles, ref);
        if (it != list->handles.end())
            EraseAt(&list->handles, it - list->handles.data);
    }
}

void fn_7100c787ec(void* self, UnkWeakTarget* target) { PassWeakHandle<fn_7100c783f8>(self, target); }
