// Unit 2510: rebuilds a marked-dirty owner's active collider list and box tree; dead weak handles are
// erased and each live item is indexed, referenced, updated and has its flags merged.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CCollisionComponent.h"
#include "game/UnkTU2510.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkBoxVector_b0236;
struct UnkItem_l10d6e8;
struct UnkTU2510Owner;

struct UnkTU2510Item : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();

    u8 pad_0x8[0x20];
    u8 field_0x28;
    UnkTU2510Owner* field_0x30;
    u32 field_0x38;
    u64 field_0x40[4];
    u8 field_0x60;
};
static_assert(__builtin_offsetof(UnkTU2510Item, field_0x60) == 0x60, "UnkTU2510Item layout");

struct UnkTU2510Owner {
    void* vtable;
    base::global::CRntVector<WeakHandle*> field_0x8;
    u8 pad_0x30[0x2c];
    u32 field_0x5c;
    u8 field_0x60[0x28];
    u8 field_0x88;
    base::global::CRntVector<WeakHandle*> field_0x90;
};
static_assert(__builtin_offsetof(UnkTU2510Owner, field_0x5c) == 0x5c, "UnkTU2510Owner layout");
static_assert(__builtin_offsetof(UnkTU2510Owner, field_0x90) == 0x90, "UnkTU2510Owner layout");

// Grows the array to at least `capacity` elements.
void fn_710010d6e8(UnkBoxVector_b0236* tree, base::global::CRntVector<UnkItem_l10d6e8*>* items);

// A counted reference to a weak handle, held while it is appended.
struct UnkHandleRef_ea584 {
    WeakHandle* handle;

    explicit UnkHandleRef_ea584(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHandleRef_ea584() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// The weak handle of `target`, created on first use (GetWeakHandle with the count set before the
// vtable, the order this unit stores them in).
static inline WeakHandle* WeakHandleOf(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

// A slot of the entries: a counted reference to a weak handle.
struct UnkHandleSlot_ea584 {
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

static inline void AppendHandle(base::global::CRntVector<WeakHandle*>& list, const UnkHandleRef_ea584& value) {
    u32 n = list.count;
    u32 new_capacity = list.capacity;
    if (new_capacity <= n && list.step != 0)
        new_capacity = list.GrownCapacity(n);
    // A capacity that doesn't grow past the count (no step) hangs, as in the original.
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_7100864cec(&list, new_capacity);
    UnkHandleSlot_ea584* slot = new (&list.data[list.count]) UnkHandleSlot_ea584();
    slot->Assign(value.handle);
    ++list.count;
}

// Moves the handle after `index` down into it.
static inline void MoveNextDown(base::global::CRntVector<WeakHandle*>& list, u64 index) {
    WeakHandle** at = &list.data[index];
    WeakHandle* next = at[1];
    *at = nullptr;
    if (next) {
        ++next->ref_count;
        if (WeakHandle* old = *at) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        *at = next;
    }
    if (WeakHandle* last = (&list.data[index])[1]) {
        if (--last->ref_count == 0)
            last->vf_0x10();
    }
}

// Removes the handle at `index`, moving the later ones down.
static inline void EraseAt(base::global::CRntVector<WeakHandle*>& list, u32 index) {
    if (index < list.count) {
        if (WeakHandle* handle = list.data[index]) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
        for (u64 i = index; i < list.count - 1; ++i)
            MoveNextDown(list, i);
        list.count = list.count - 1;
    }
}

void fn_7100d59dd8(UnkScenarioSub* sub) {
    UnkTU2510Owner* self = reinterpret_cast<UnkTU2510Owner*>(sub);
    if (!self->field_0x88)
        return;

    self->field_0x5c = 0;
    base::global::CRntVector<WeakHandle*>& entries = self->field_0x90;
    for (u32 i = 0; i < entries.count; ++i) {
        if (WeakHandle* entry = entries.data[i]) {
            if (--entry->ref_count == 0)
                entry->vf_0x10();
        }
    }
    entries.count = 0;
    fn_7100864cec(&entries, self->field_0x8.count);

    base::global::CRntVector<UnkItem_l10d6e8*> active(5);
    active.Reserve(self->field_0x8.count);

    WeakHandle** it = self->field_0x8.data;
    while (&self->field_0x8.data[self->field_0x8.count] != it) {
        WeakHandle* handle = *it;
        UnkTU2510Item* item = handle ? static_cast<UnkTU2510Item*>(handle->target) : nullptr;
        if (!item) {
            u32 index = static_cast<u32>(it - self->field_0x8.data);
            EraseAt(self->field_0x8, index);
            it = &self->field_0x8.data[index];
            continue;
        }
        if (item->field_0x28) {
            u32 index = entries.count;
            item->field_0x30 = self;
            item->field_0x38 = index;
            {
                UnkHandleRef_ea584 ref(WeakHandleOf(item));
                AppendHandle(entries, ref);
            }
            if (item->field_0x60)
                item->vf_0x98();
            active.PushBackCopy(reinterpret_cast<UnkItem_l10d6e8*>(&item->field_0x40));
            self->field_0x5c = self->field_0x5c | item->vf_0x58();
        }
        ++it;
    }

    fn_710010d6e8(reinterpret_cast<UnkBoxVector_b0236*>(&self->field_0x60), &active);
    self->field_0x88 = 0;
    active.Free();
}
