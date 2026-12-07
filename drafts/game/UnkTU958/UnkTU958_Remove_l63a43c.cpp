// Unit 958: removes an actor that has an "AI" component from the record: drops its entry's reference,
// takes it out of the list of weak references, and moves the record's current one to the list's first
// entry (or clears it when the list is empty). Names and layouts are placeholders.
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
    WeakHandle* ref;  // 0x20
    u8 pad_0x28[0x8];
};

struct UnkWeakRefNode_63a43c {
    WeakHandle* ref;
    UnkWeakRefNode_63a43c* next;
};

struct UnkAIList_63a43c {
    u8 pad_0x0[0x8];
    UnkEntry_63a43c* entries;  // 0x8
    u32 entry_count;           // 0x10
    u8 pad_0x14[0x30 - 0x14];
    UnkHandleList handles;  // 0x30
    base::UnkLinkedList<UnkWeakRefNode_63a43c> actors;  // 0x38
    u8 pad_0x60[0xa0 - 0x60];
    WeakHandle* current;  // 0xa0
};
static_assert(__builtin_offsetof(UnkAIList_63a43c, actors) == 0x38, "layout");
static_assert(__builtin_offsetof(UnkAIList_63a43c, current) == 0xa0, "layout");

static inline UnkWeakTarget* TargetOf(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

static inline UnkEntry_63a43c* FindEntry(UnkAIList_63a43c* self, UnkWeakTarget* actor) {
    UnkEntry_63a43c* end = self->entries + self->entry_count;
    for (UnkEntry_63a43c* entry = self->entries; entry != end; ++entry) {
        if (TargetOf(entry->ref) == actor)
            return entry;
    }
    return nullptr;
}

void fn_710063a43c(UnkAIList_63a43c* self, void* item) {
    if (!base::reflection::refl_FindTyped<UnkRefl_fn_710063a360>(item))
        return;
    UnkWeakTarget* actor = static_cast<UnkWeakTarget*>(item);
    if (self->entry_count != 0) {
        if (UnkEntry_63a43c* entry = FindEntry(self, actor))
            ResetRef(&entry->ref);
    }
    {
        UnkHandleList* handles = &self->handles;
        WeakHandle* handle = GetWeakHandle(actor);
        UnkRefPtr ref = {nullptr};
        if (handle) {
            ++handle->ref_count;
            ref.field_0x0 = handle;
        }
        fn_710059cecc(handles, ref);
    }
    if (self->actors.count == 0) {
        ResetRef(&self->current);
        return;
    }
    if (TargetOf(self->current) != actor)
        return;
    UnkWeakRefNode_63a43c* first = self->actors.head;
    if (&self->current != &first->ref)
        CopyWeakRef(&self->current, first->ref);
}
