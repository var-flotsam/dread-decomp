// Unit 2510: removes a collider group from its owner: drops the owner's records of the group's items and its
// weak handle in the owner's handle list, then tells each matching listener. Names and layouts are placeholders.
#include <algorithm>
#include <new>

#include "../../../src/game_s7/UnkIter.h"
#include "base/UnkCountedArray.h"
#include "game/UnkTU2510.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A tracked object's record: the object it stands for is `key`.
struct UnkTrackedEntry { void* vt; u32 refCount; u32 pad; void* key; };
struct UnkSet {
    void* vt;
    UnkTrackedEntry** slots;
    u32 count;
    UnkIter<UnkTrackedEntry*> begin() { return UnkIter<UnkTrackedEntry*>{slots}; }
    UnkIter<UnkTrackedEntry*> end() { return UnkIter<UnkTrackedEntry*>{slots + count}; }
};
void fn_7100d5a9e4(UnkSet* self, UnkTrackedEntry** it);
void fn_7100c787ec(void* self, UnkWeakTarget* target);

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
    u8 pad_0x3c[0x124 - 0x3c];
    base::UnkCountedArray<void*, 16> items;  // 0x124
};
static_assert(__builtin_offsetof(UnkGroup_ld5ac50, items) == 0x124, "layout");

// One 0x90-byte listener of the owner.
struct UnkListener_ld5ac50 {
    u8 pad_0x0[0x8];
    u32 layers;  // 0x8
    u8 pad_0xc[0x84];
};

// A slot of the handle list: a counted reference to a weak handle.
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

struct UnkHandleList_ld5ac50 {
    WeakHandle** data;
    u32 count;  // 0x8

    void EraseAt(u32 index) {
        Release(data[index]);
        for (u64 i = index; i < count - 1; ++i) {
            WeakHandle** at = &data[i];
            WeakHandle* next = at[1];
            UnkHandleSlot_ld5ac50* slot = new (at) UnkHandleSlot_ld5ac50();
            slot->Assign(next);
            Release((&data[i])[1]);
        }
        count = count - 1;
    }
};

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

struct UnkOwner_ld5ac50 {
    u8 pad_0x0[0x30];
    UnkHandleList_ld5ac50 handles;  // 0x30
    u8 pad_0x40[0xb8 - 0x40];
    base::UnkCountedArray<UnkListener_ld5ac50, 1> listeners;  // 0xb8
};
static_assert(__builtin_offsetof(UnkOwner_ld5ac50, listeners) == 0xb8, "layout");

static inline UnkWeakTarget* TargetOf(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

void fn_7100d5ac50(void* owner, UnkStruct_7100861148_Collider* collider) {
    UnkOwner_ld5ac50* self = static_cast<UnkOwner_ld5ac50*>(owner);
    UnkGroup_ld5ac50* group = reinterpret_cast<UnkGroup_ld5ac50*>(collider);
    UnkSet* set = static_cast<UnkSet*>(owner);

    for (void** item = group->items.begin(); item != group->items.end(); ++item) {
        void* key = *item;
        auto it = std::find_if(set->begin(), set->end(), [key](UnkTrackedEntry* e) { return e && e->key == key; });
        if (it != set->end())
            fn_7100d5a9e4(set, it.p);
    }

    {
        UnkHandleRef_ld5ac50 handle(GetWeakHandle(group));
        u32 i;
        for (i = 0; i < self->handles.count; ++i) {
            if (TargetOf(self->handles.data[i]) == TargetOf(handle.handle))
                break;
        }
        if (i < self->handles.count)
            self->handles.EraseAt(i);
    }

    group->field_0x30 = 0;
    group->field_0x38 = 0xffffffff;
    for (UnkListener_ld5ac50* l = self->listeners.begin(); l != self->listeners.end(); ++l) {
        if (l->layers & group->vf_0x58())
            fn_7100c787ec(l, group);
    }
}
