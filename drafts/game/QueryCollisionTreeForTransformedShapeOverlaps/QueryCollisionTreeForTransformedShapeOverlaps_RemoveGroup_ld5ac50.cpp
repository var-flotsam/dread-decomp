// Unit 2510: removes a collider group from its owner: drops the owner's records of the group's items and its
// weak handle in the owner's handle list, then tells each matching listener.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s7/UnkIter.h"
#include "base/UnkCountedArray.h"
#include "game/UnkTU2178.h"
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
    // The record of `key`, or the end.
    UnkIter<UnkTrackedEntry*> Find(void* const& key) {
        for (UnkIter<UnkTrackedEntry*> it = begin(); it != end(); ++it)
            if (*it && (*it)->key == key)
                return it;
        return end();
    }
};
void fn_7100d5a9e4(UnkSet* self, UnkTrackedEntry** it);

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

static inline void Release(WeakHandle* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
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
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};

namespace {
struct UnkHandleList_ld5ac50 {
    WeakHandle** data;
    u32 count;  // 0x8

    // Moves the handle after `index` down into it.
    void MoveNextDown(u64 index) {
        WeakHandle** at = &data[index];
        WeakHandle* next = at[1];
        *at = nullptr;
        if (next) {
            ++next->ref_count;
            Release(*at);
            *at = next;
        }
        Release((&data[index])[1]);
    }
    void EraseAt(u32 index) {
        if (index < count) {
            Release(data[index]);
            for (u64 i = index; i < count - 1; ++i)
                MoveNextDown(i);
            count = count - 1;
        }
    }
    // The index of the first handle that points where `wanted` does, or -1.
    u32 IndexOf(const UnkHandleRef_ld5ac50& wanted) const {
        for (u32 i = 0; i < count; ++i) {
            if ((data[i] ? data[i]->target : nullptr) == wanted.Get())
                return i;
        }
        return 0xffffffff;
    }
    // Removes the handle of `target`.
    void Remove(UnkWeakTarget* target) {
        UnkHandleRef_ld5ac50 wanted(GetWeakHandle(target));
        EraseAt(IndexOf(wanted));
    }
};
}  // namespace

struct UnkOwner_ld5ac50 {
    u8 pad_0x0[0x30];
    UnkHandleList_ld5ac50 handles;  // 0x30
    u8 pad_0x40[0xb8 - 0x40];
    base::UnkCountedArray<UnkListener_ld5ac50, 1> listeners;  // 0xb8
};
static_assert(__builtin_offsetof(UnkOwner_ld5ac50, listeners) == 0xb8, "layout");

void fn_7100d5ac50(void* owner, UnkStruct_7100861148_Collider* collider) {
    UnkOwner_ld5ac50* self = static_cast<UnkOwner_ld5ac50*>(owner);
    UnkGroup_ld5ac50* group = reinterpret_cast<UnkGroup_ld5ac50*>(collider);
    UnkSet* set = static_cast<UnkSet*>(owner);

    for (void** item = group->items.begin(); item != group->items.end(); ++item) {
        UnkIter<UnkTrackedEntry*> record = set->Find(*item);
        if (set->end() != record)
            fn_7100d5a9e4(set, record.p);
    }

    self->handles.Remove(group);

    group->field_0x30 = 0;
    group->field_0x38 = 0xffffffff;
    for (UnkListener_ld5ac50 *listener = self->listeners.begin(), *last = self->listeners.end(); listener != last;
         ++listener) {
        if (group->vf_0x58() & listener->layers)
            fn_7100c787ec(listener, group);
    }
}
