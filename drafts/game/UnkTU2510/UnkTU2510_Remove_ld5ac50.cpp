// Unit 2510: removes a collider group from its owner: drops the owner's records of the group's items,
// its weak handle from the owner's handle list, and lets each matching listener of the owner know.
// Names and layouts are placeholders.
#include <algorithm>
#include <new>

#include "../../../src/game_s7/UnkIter.h"
#include "game/UnkTU2510.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// Signatures as src/game/UnkTU2510/fn_7100d5abfc.cpp and src/game_aca57c/fn_7100c782d0.cpp declare them.
struct UnkSet;
struct UnkTrackedEntry;
void fn_7100d5a9e4(UnkSet* self, UnkTrackedEntry** it);
void fn_7100c787ec(void* self, UnkWeakTarget* target);

// The group's items: a fixed-capacity list (capacity unknown).
struct UnkItemList_ld5ac50 {
    u32 field_0x0;
    u32 count;  // 0x4
    void* data[16];  // 0x8

    UnkIter<void*> begin() { return UnkIter<void*>{data}; }
    UnkIter<void*> end() { return begin() + count; }
};

struct UnkGroup_ld5ac50 : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();  // the layers the group is in

    u8 pad_0x8[0x28];
    u64 field_0x30;
    u32 field_0x38;
    u8 pad_0x3c[0x120 - 0x3c];
    UnkItemList_ld5ac50 items;  // 0x120
};
static_assert(__builtin_offsetof(UnkGroup_ld5ac50, items) == 0x120, "");

// One 0x90-byte listener of the owner.
struct UnkListener_ld5ac50 {
    u8 pad_0x0[0x8];
    u32 layers;  // 0x8
    u8 pad_0xc[0x84];
};

struct UnkOwner_ld5ac50 {
    void* vt;
    WeakHandle** records;  // 0x8
    u32 record_count;  // 0x10
    u8 pad_0x14[0x1c];
    WeakHandle** handles;  // 0x30
    u32 handle_count;  // 0x38
    u8 pad_0x3c[0xb8 - 0x3c];
    u32 listener_count;  // 0xb8
    UnkListener_ld5ac50 listeners[1];  // 0xbc
};
static_assert(__builtin_offsetof(UnkOwner_ld5ac50, listeners) == 0xbc, "");

static inline WeakHandle* HandleOf(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        handle->target = target;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        AssignRef(slot, handle);
    }
    return handle;
}

// A counted reference to a weak handle.
struct UnkHandleRef_ld5ac50 {
    WeakHandle* handle;

    explicit UnkHandleRef_ld5ac50(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHandleRef_ld5ac50() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

struct UnkHandleSlot_ld5ac50 {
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

static inline void Release(WeakHandle* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

static inline UnkWeakTarget* TargetOf(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

void fn_7100d5ac50(void* owner, UnkStruct_7100861148_Collider* group_) {
    UnkOwner_ld5ac50* self = static_cast<UnkOwner_ld5ac50*>(owner);
    UnkGroup_ld5ac50* group = reinterpret_cast<UnkGroup_ld5ac50*>(group_);

    void** items = group->items.data;
    for (void** item = items; item != items + group->items.count; ++item) {
        void* key = *item;
        UnkIter<WeakHandle*> begin{self->records};
        UnkIter<WeakHandle*> end{self->records + self->record_count};
        UnkIter<WeakHandle*> it = std::find_if(begin, end, [key](WeakHandle* e) { return e && e->target == key; });
        if (it.p != end.p)
            fn_7100d5a9e4(reinterpret_cast<UnkSet*>(self), reinterpret_cast<UnkTrackedEntry**>(it.p));
    }

    {
        UnkHandleRef_ld5ac50 handle(HandleOf(group));
        u32 i;
        for (i = 0; i < self->handle_count; ++i) {
            if (TargetOf(self->handles[i]) == TargetOf(handle.handle))
                break;
        }
        if (i < self->handle_count) {
            Release(self->handles[i]);
            u32 j;
            for (j = i; j < self->handle_count - 1; ++j) {
                UnkHandleSlot_ld5ac50* slot = new (&self->handles[j]) UnkHandleSlot_ld5ac50();
                slot->Assign(self->handles[j + 1]);
                Release(self->handles[j + 1]);
            }
            self->handle_count = self->handle_count - 1;
        }
    }

    group->field_0x30 = 0;
    group->field_0x38 = 0xffffffff;
    for (UnkListener_ld5ac50 *l = self->listeners, *end = self->listeners + self->listener_count; l != end; ++l) {
        if (l->layers & group->vf_0x58())
            fn_7100c787ec(l, group);
    }
}
