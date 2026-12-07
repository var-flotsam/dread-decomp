// Unit 852, fn_710059d3ec: removes `owner` from the record's list of counted weak references and,
// when it was the record's current target, moves that on to the list's first entry (or to nothing
// when the list is now empty). Names and layouts are placeholders.
#include "game/UnkHandleList.h"
#include "game/UnkRefList_l59cecc.h"
#include "game/UnkTU852.h"
#include "game_s2/WeakHandle.h"

struct UnkTargetRecord_59d3ec {
    u8 pad_0x0[0x8];
    UnkRefList_l59cecc targets;
    u8 pad_0x38[0xe8 - 0x38];
    WeakHandle* current;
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

static inline UnkWeakTarget* TargetOf(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

// A counted reference to the weak handle of `actor` (null when it has none).
static inline UnkRefPtr WeakRefTo(UnkWeakTarget* actor) {
    WeakHandle* handle = GetWeakHandle(actor);
    UnkRefPtr ref;
    ref.field_0x0 = nullptr;
    if (handle) {
        ++handle->ref_count;
        ref.field_0x0 = handle;
    }
    return ref;
}

static inline s32 IndexOf(UnkRefList_l59cecc* list, UnkWeakTarget* actor) {
    UnkHeldWeakRef_59d3ec ref(GetWeakHandle(actor));
    s32 index = 0;
    for (UnkRefNode_l59cecc* node = list->head; node; node = node->next, ++index) {
        if (RefTarget(node->ref) == TargetOf(ref.handle))
            return index;
    }
    return -1;
}

void fn_710059d3ec(void* member, UnkGooplotOwner* owner) {
    auto* self = static_cast<UnkTargetRecord_59d3ec*>(member);
    auto* actor = reinterpret_cast<UnkWeakTarget*>(owner);
    UnkRefList_l59cecc* list = &self->targets;
    if (IndexOf(list, actor) < 0)
        return;
    fn_710059cecc(reinterpret_cast<UnkHandleList*>(list), WeakRefTo(actor));

    WeakHandle** current = &self->current;
    if (TargetOf(*current) == actor && list->count != 0) {
        UnkRefNode_l59cecc* first = list->head;
        if (current != reinterpret_cast<WeakHandle**>(&first->ref))
            CopyWeakRef(current, static_cast<WeakHandle*>(first->ref.field_0x0));
    } else if (list->count == 0) {
        ResetRef(current);
    }
}
