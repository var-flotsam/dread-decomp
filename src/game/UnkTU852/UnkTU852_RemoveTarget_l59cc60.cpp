// Unit 852, fn_710059cc60: removes `actor` from the record's list of counted weak references when
// the list refers to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHandleList.h"
#include "game/UnkRefList_l59cecc.h"
#include "game/UnkTU852.h"
#include "game_s2/WeakHandle.h"

struct UnkTargetRecord_59cc60 {
    u8 pad_0x0[0x78];
    UnkRefList_l59cecc targets;
};
static_assert(__builtin_offsetof(UnkTargetRecord_59cc60, targets) == 0x78, "layout");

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

// A counted reference to a weak handle, held for the length of a scope.
struct UnkHeldWeakRef_59cc60 {
    WeakHandle* handle;

    explicit UnkHeldWeakRef_59cc60(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldWeakRef_59cc60() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
};

static inline s32 IndexOf(UnkRefList_l59cecc* list, UnkWeakTarget* actor) {
    UnkHeldWeakRef_59cc60 ref(GetWeakHandle(actor));
    s32 index = 0;
    for (UnkRefNode_l59cecc* node = list->head; node; node = node->next, ++index) {
        if (RefTarget(node->ref) == (ref.handle ? ref.handle->target : nullptr))
            return index;
    }
    return -1;
}

void fn_710059cc60(UnkTargetRecord_59cc60* self, UnkWeakTarget* actor) {
    if (IndexOf(&self->targets, actor) < 0)
        return;
    fn_710059cecc(reinterpret_cast<UnkHandleList*>(&self->targets), WeakRefTo(actor));
}
