// CForcedMovementAreaComponent's unit (1256): when a collider enters and its target is listed for the
// collision component's owner, appends its weak handle to the area's list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game_s2/WeakHandle.h"
#include "types.h"
#include "../../../src/game_s7/UnkIter.h"

using base::reflection::ReflectedObject;

struct UnkAreaCollider_A5_b65;

// The collider as a weak-handle target: its entity (+0x10) and the id of what it belongs to (+0x20).
struct UnkCollider_l7eb998 : UnkWeakTarget {
    u64 field_0x8;
    ReflectedObject* entity;
    u64 field_0x18;
    u64 owner;
};

struct UnkKeyed_l7eb998 {
    u8 pad_0x0[0x30];
    u64 id;
};

// The entity as a collision component: what it is attached to (+0x30).
struct UnkCollision_l7eb998 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkKeyed_l7eb998* owner;
};

static inline u64 OwnerOf(WeakHandle* handle) {
    return static_cast<UnkCollider_l7eb998*>(handle->target)->owner;
}

// A counted reference to a weak handle, held while it is appended.
struct UnkHandleRef_l7eb998 {
    WeakHandle* handle;

    explicit UnkHandleRef_l7eb998(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHandleRef_l7eb998() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// A counted reference to a handle of the area's list (which holds no nulls), held while it is looked at.
struct UnkHeldHandle_l7eb998 {
    WeakHandle* handle;

    explicit UnkHeldHandle_l7eb998(WeakHandle* p) : handle(p) { ++handle->ref_count; }
    ~UnkHeldHandle_l7eb998() {
        if (--handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// A slot of the area's list: a counted reference to a weak handle.
struct UnkHandleSlot_l7eb998 {
    WeakHandle* handle;

    void Assign(WeakHandle* p) {
        if (p) {
            ++p->ref_count;
            if (WeakHandle* old = handle) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            handle = p;
        }
    }
};

using UnkHandleList_l7eb998 = base::global::CRntVector<WeakHandle*>;

void fn_71007ed3a4(UnkHandleList_l7eb998* list, u32 capacity);

static inline UnkIter<WeakHandle*> Begin(const UnkHandleList_l7eb998* list) {
    return {list->data};
}

static inline UnkIter<WeakHandle*> End(const UnkHandleList_l7eb998* list) {
    return {list->data + list->count};
}

// The first handle of the list whose target has the collider's owner, or the end.
static inline UnkIter<WeakHandle*> FindSameOwner(const UnkHandleList_l7eb998* list,
                                                 const UnkCollider_l7eb998* collider) {
    for (UnkIter<WeakHandle*> it = Begin(list); it != End(list); ++it) {
        if (collider->owner == OwnerOf(*it))
            return it;
    }
    return End(list);
}

// One list of collider handles per key.
struct UnkForcedMovementMap_l7eb998 {
    UnkHandleList_l7eb998* values;
    u64* keys;
    u32 count;

    UnkHandleList_l7eb998* Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return values + i;
        return values + count;
    }
};

struct UnkForcedMovementArea_A5_b65 {
    u8 pad_0x0[0x48];
    UnkForcedMovementMap_l7eb998 entries;  // 0x48
    u8 pad_0x5c[0x70 - 0x60];
    UnkHandleList_l7eb998 inside;  // 0x70
};
static_assert(__builtin_offsetof(UnkForcedMovementArea_A5_b65, inside) == 0x70, "inside");

static inline void AppendHandle(UnkHandleList_l7eb998& list, const UnkHandleRef_l7eb998& value) {
    u32 n = list.count;
    u32 new_capacity = list.capacity;
    if (new_capacity <= n && list.step != 0)
        new_capacity = list.GrownCapacity(n);
    // A capacity that doesn't grow past the count (no step) hangs, as in the original.
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_71007ed3a4(&list, new_capacity);
    UnkHandleSlot_l7eb998* slot = new (&list.data[list.count]) UnkHandleSlot_l7eb998();
    slot->Assign(value.handle);
    ++list.count;
}

void fn_71007eb998(UnkForcedMovementArea_A5_b65* self, UnkAreaCollider_A5_b65* entered) {
    UnkCollider_l7eb998* collider = reinterpret_cast<UnkCollider_l7eb998*>(entered);
    ReflectedObject* entity = collider->entity;
    UnkCollision_l7eb998* collision =
        fn_710009d50c(entity->refl_GetDynamicClass(), fn_710085fc44())
            ? static_cast<UnkCollision_l7eb998*>(entity)
            : nullptr;
    UnkHandleList_l7eb998* entry = self->entries.Find(collision->owner->id);
    if (entry == self->entries.values + self->entries.count)
        return;

    const UnkIter<WeakHandle*> listed = FindSameOwner(entry, collider);
    for (WeakHandle **it = self->inside.data, **end = it + self->inside.count; it != end; ++it) {
        UnkHeldHandle_l7eb998 held(*it);
        if (OwnerOf(held.handle) == collider->owner)
            return;
    }
    if (End(entry) == listed)
        return;

    UnkHandleRef_l7eb998 handle(GetWeakHandle(collider));
    AppendHandle(self->inside, handle);
}
