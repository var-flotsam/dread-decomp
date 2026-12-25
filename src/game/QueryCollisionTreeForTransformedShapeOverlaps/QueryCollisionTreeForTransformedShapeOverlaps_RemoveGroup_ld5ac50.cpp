// Unit 2510: drops the owner's records of the objects a collider lists and the collider's own weak handle from the
// owner's list, then calls fn_7100c787ec for each of the owner's elements that shares a bit with its vf_0x58.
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
};

// The record of `key` in the set, or the end.
static inline UnkIter<UnkTrackedEntry*> FindRecord(UnkSet& set, void* const& key) {
    for (UnkIter<UnkTrackedEntry*> it = set.begin(); it != set.end(); ++it)
        if (*it && (*it)->key == key)
            return it;
    return set.end();
}
void fn_7100d5a9e4(UnkSet* self, UnkTrackedEntry** it);

struct UnkCollider_ld5ac50 : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();

    u8 pad_0x8[0x28];
    u64 field_0x30;
    u32 field_0x38;
    u8 pad_0x3c[0x124 - 0x3c];
    base::UnkCountedArray<void*, 16> field_0x124;
};
static_assert(__builtin_offsetof(UnkCollider_ld5ac50, field_0x124) == 0x124, "layout");

struct UnkElement_ld5ac50 {
    u8 pad_0x0[0x8];
    u32 field_0x8;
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
    // Removes the first handle that points at `target`.
    void Remove(UnkWeakTarget* target) {
        UnkHandleRef_ld5ac50 wanted(GetWeakHandle(target));
        for (u64 i = 0; i < count; ++i) {
            if ((data[i] ? data[i]->target : nullptr) == wanted.Get()) {
                EraseAt(static_cast<u32>(i));
                break;
            }
        }
    }
};
}  // namespace

struct UnkOwner_ld5ac50 {
    u8 pad_0x0[0x30];
    UnkHandleList_ld5ac50 handles;  // 0x30
    u8 pad_0x40[0xb8 - 0x40];
    base::UnkCountedArray<UnkElement_ld5ac50, 1> field_0xb8;
};
static_assert(__builtin_offsetof(UnkOwner_ld5ac50, field_0xb8) == 0xb8, "layout");

void fn_7100d5ac50(void* owner, UnkStruct_7100861148_Collider* collider) {
    UnkOwner_ld5ac50* self = static_cast<UnkOwner_ld5ac50*>(owner);
    UnkCollider_ld5ac50* object = reinterpret_cast<UnkCollider_ld5ac50*>(collider);
    UnkSet* set = static_cast<UnkSet*>(owner);

    for (void** item = object->field_0x124.begin(); item != object->field_0x124.end(); ++item) {
        UnkIter<UnkTrackedEntry*> record = FindRecord(*set, *item);
        if (set->end() != record)
            fn_7100d5a9e4(set, record.p);
    }

    self->handles.Remove(object);

    object->field_0x30 = 0;
    object->field_0x38 = 0xffffffff;
    for (UnkElement_ld5ac50 *element = self->field_0xb8.begin(), *last = self->field_0xb8.end(); element != last;
         ++element) {
        if (object->vf_0x58() & element->field_0x8)
            fn_7100c787ec(element, object);
    }
}
