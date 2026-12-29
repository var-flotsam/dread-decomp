// Unit 852, fn_710059c970: adds `actor` to a list of weak references unless the list already refers
// to it (the list's nodes come from its allocator and are appended at the tail).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "game/UnkHeldRef_ld59994.h"
#include "game_s2/WeakHandle.h"

struct UnkWeakRefNode_59c970 {
    WeakHandle* ref;
    UnkWeakRefNode_59c970* next;
};

using UnkWeakRefList_59c970 = base::UnkLinkedList<UnkWeakRefNode_59c970>;

struct UnkWeakRefOwner_59c970 {
    u8 pad_0x0[0x80];
    UnkWeakRefList_59c970 refs;
};

static inline UnkWeakTarget* TargetOf(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

static inline s32 IndexOf(UnkWeakRefList_59c970* list, UnkWeakTarget* actor) {
    UnkHeldRef_ld59994 ref(GetWeakHandle(actor));
    s32 index = 0;
    for (UnkWeakRefNode_59c970* node = list->head; node; node = node->next, ++index) {
        if (TargetOf(node->ref) == TargetOf(ref.handle))
            return index;
    }
    return -1;
}

static inline void Append(UnkWeakRefList_59c970* list, UnkWeakTarget* actor) {
    UnkHeldRef_ld59994 ref(GetWeakHandle(actor));
    auto* node = static_cast<UnkWeakRefNode_59c970*>(
        list->allocator->Allocate(sizeof(UnkWeakRefNode_59c970), 8, list->flags));
    if (node) {
        node->ref = nullptr;
        AssignRef(&node->ref, ref.handle);
        node->next = nullptr;
        list->PushBack(node);
    }
}

void AppendWeakRefIfAbsent(void* owner_, void* actor_) {
    UnkWeakRefList_59c970* list = &static_cast<UnkWeakRefOwner_59c970*>(owner_)->refs;
    UnkWeakTarget* actor = static_cast<UnkWeakTarget*>(actor_);
    if (IndexOf(list, actor) >= 0)
        return;
    Append(list, actor);
}
