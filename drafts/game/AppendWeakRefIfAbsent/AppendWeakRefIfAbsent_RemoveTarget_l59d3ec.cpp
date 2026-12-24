// Unit 852: removes `owner` from the record's list of counted weak references and, when it was the
// record's current target, moves that on to the list's first entry (or to nothing when the list is now
// empty). Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkHandleList.h"
#include "game/UnkRefList_l59cecc.h"
#include "game/UnkTU852.h"
#include "game_s2/WeakHandle.h"

struct UnkTargetRecord_59d3ec {
    u8 pad_0x0[0x8];
    UnkRefList_l59cecc targets;
    u8 pad_0x38[0xe8 - 0x38];
    UnkRefObject* current;  // 0xe8, a WeakHandle
};
static_assert(__builtin_offsetof(UnkTargetRecord_59d3ec, current) == 0xe8, "layout");

// A counted reference to a weak handle, held for the length of a scope.
struct UnkHeldWeakRef_59d3ec {
    WeakHandle* handle;

    explicit UnkHeldWeakRef_59d3ec(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldWeakRef_59d3ec() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
};

// What a counted reference to a weak handle points at.
static inline UnkWeakTarget* TargetOf(UnkRefObject* ref) {
    return ref ? static_cast<WeakHandle*>(ref)->target : nullptr;
}

// The weak handle of `target` as the counted object the references hold.
static inline UnkRefObject* HandleOf(UnkWeakTarget* target) {
    return GetWeakHandle(target);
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

static inline s32 IndexOf(UnkRefList_l59cecc* list, UnkWeakTarget* actor) {
    UnkHeldWeakRef_59d3ec ref(GetWeakHandle(actor));
    s32 index = 0;
    for (UnkRefNode_l59cecc* node = list->head; node; node = node->next, ++index) {
        if (RefTarget(node->ref) == (ref.handle ? ref.handle->target : nullptr))
            return index;
    }
    return -1;
}

static inline void RemoveTarget(UnkTargetRecord_59d3ec* self, UnkWeakTarget* actor) {
    if (IndexOf(&self->targets, actor) < 0)
        return;
    fn_710059cecc(reinterpret_cast<UnkHandleList*>(&self->targets), WeakRefTo(actor));

    if (TargetOf(self->current) == actor && self->targets.count != 0) {
        UnkRefNode_l59cecc* first = self->targets.head;
        if (&self->current != &first->ref.ptr) {
            UnkWeakTarget* target = TargetOf(first->ref.ptr);
            AssignRef(&self->current, target ? HandleOf(target) : nullptr);
        }
    } else if (self->targets.count == 0) {
        ResetRef(&self->current);
    }
}

void fn_710059d3ec(void* member, UnkGooplotOwner* owner) {
    RemoveTarget(static_cast<UnkTargetRecord_59d3ec*>(member), reinterpret_cast<UnkWeakTarget*>(owner));
}
