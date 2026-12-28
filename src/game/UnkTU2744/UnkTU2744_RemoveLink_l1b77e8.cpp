// Unit 2744 (gui/scripts/guimanager.lua): removes the entry for an object from a list of counted weak references
// (the first one that points at the same object as the given one; the ends are tried first).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU2744.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The object a counted weak-handle reference points at, or null.
static inline UnkWeakTarget* RefTarget(const UnkRefPtr& ref) {
    auto* handle = static_cast<WeakHandle*>(ref.ptr);
    return handle ? handle->target : nullptr;
}

static inline bool PointsAtSame(const UnkRefPtr& ref, const UnkRefPtr& key) {
    UnkWeakTarget* target = RefTarget(ref);
    return RefTarget(key) == target;
}

struct UnkRefNode_l1b77e8 {
    UnkRefPtr ref;
    UnkRefNode_l1b77e8* next;
    UnkRefNode_l1b77e8* prev;
};

struct UnkRefList_l1b77e8 {
    u8 unk_0x0[8];
    s32 count;
    UnkRefNode_l1b77e8* head;
    UnkRefNode_l1b77e8* tail;
    u32 flags;
    base::IAllocator* allocator;

    // Drops an unlinked node's reference and frees it.
    void Destroy(UnkRefNode_l1b77e8* node) {
        if (UnkRefObject* obj = node->ref.ptr) {
            if (--obj->ref_count == 0)
                obj->vf_0x10();
        }
        allocator->Free(node);
    }
    void PopFront() {
        UnkRefNode_l1b77e8* node = head;
        head = node->next;
        if (head)
            head->prev = nullptr;
        Destroy(node);
        if (--count == 0)
            tail = head;
    }
    void PopBack() {
        UnkRefNode_l1b77e8* node = tail;
        tail = node->prev;
        if (tail)
            tail->next = nullptr;
        Destroy(node);
        if (--count == 0)
            tail = head;
    }
};
static_assert(__builtin_offsetof(UnkRefList_l1b77e8, allocator) == 0x28, "UnkRefList_l1b77e8 layout");

void fn_71011b77e8(UnkRefList_l1b77e8* self, const UnkRefPtr& key) {
    if (self->head && PointsAtSame(self->head->ref, key)) {
        self->PopFront();
        return;
    }
    if (self->tail && PointsAtSame(self->tail->ref, key)) {
        self->PopBack();
        return;
    }
    for (UnkRefNode_l1b77e8* node = self->head; node; node = node->next) {
        if (PointsAtSame(key, node->ref)) {
            node->prev->next = node->next;
            if (node->next)
                node->next->prev = node->prev;
            --self->count;
            self->Destroy(node);
            return;
        }
    }
}
