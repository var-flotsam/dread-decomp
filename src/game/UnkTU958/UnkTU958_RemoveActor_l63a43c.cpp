// Unit 958: removes an actor that has an "AI" component from the record: drops its entry's reference,
// takes it out of the list of weak references, and moves the record's current one to the list's first
// entry (or clears it when the list is empty).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkHandleList.h"
#include "game/UnkTU852.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRefl_fn_710063a360;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_710063a360>(void*);

struct UnkEntry_63a43c {
    u8 pad_0x0[0x20];
    UnkRefObject* ref;  // 0x20, a WeakHandle
    u8 pad_0x28[0x8];
};

struct UnkWeakRefNode_63a43c {
    UnkRefObject* ref;  // a WeakHandle
    UnkWeakRefNode_63a43c* next;
};

struct UnkAITargetSet_l63a43c {
    u8 pad_0x0[0x8];
    UnkEntry_63a43c* entries;  // 0x8
    u32 entry_count;           // 0x10
    u8 pad_0x14[0x30 - 0x14];
    UnkHandleList handles;  // 0x30
    base::UnkLinkedList<UnkWeakRefNode_63a43c> actors;  // 0x38
    u8 pad_0x60[0xa0 - 0x60];
    UnkRefObject* current;  // 0xa0, a WeakHandle
};
static_assert(__builtin_offsetof(UnkAITargetSet_l63a43c, actors) == 0x38, "layout");
static_assert(__builtin_offsetof(UnkAITargetSet_l63a43c, current) == 0xa0, "layout");

// What a counted reference to a weak handle points at.
static inline UnkWeakTarget* TargetOf(UnkRefObject* ref) {
    return ref ? static_cast<WeakHandle*>(ref)->target : nullptr;
}

// The weak handle of `target` as the counted object the references hold.
static inline UnkRefObject* HandleOf(UnkWeakTarget* target) {
    return GetWeakHandle(target);
}

static inline UnkEntry_63a43c* FindEntry(UnkAITargetSet_l63a43c* self, UnkWeakTarget* actor) {
    UnkEntry_63a43c* end = self->entries + self->entry_count;
    for (UnkEntry_63a43c* entry = self->entries; entry != end; ++entry) {
        if (TargetOf(entry->ref) == actor)
            return entry;
    }
    return nullptr;
}

// A counted reference to the weak handle of `actor` (null when it has none).
static inline UnkRefPtr WeakRefTo(UnkWeakTarget* actor) {
    WeakHandle* handle = GetWeakHandle(actor);
    UnkRefPtr ref;
    ref.ptr = nullptr;
    if (handle) {
        ++handle->ref_count;
        ref.ptr = handle;
    }
    return ref;
}

void fn_710063a43c(UnkAITargetSet_l63a43c* self, UnkWeakTarget* actor) {
    if (!base::reflection::refl_FindTyped<UnkRefl_fn_710063a360>(actor))
        return;
    if (self->entry_count != 0) {
        if (UnkEntry_63a43c* entry = FindEntry(self, actor))
            ResetRef(&entry->ref);
    }
    fn_710059cecc(&self->handles, WeakRefTo(actor));
    if (self->actors.count == 0) {
        ResetRef(&self->current);
    } else if (TargetOf(self->current) == actor) {
        UnkWeakRefNode_63a43c* first = self->actors.head;
        if (&self->current != &first->ref) {
            UnkWeakTarget* target = TargetOf(first->ref);
            AssignRef(&self->current, target ? HandleOf(target) : nullptr);
        }
    }
}
