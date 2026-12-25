// Unit 2744 (gui/scripts/guimanager.lua): the GUI root is told that an object gained the property
// game/UnkGuiDisplayObject.h describes: unless its list already refers to the object, a weak
// reference to it goes into the list, ordered by the objects' priority (+0x138; negative ones go
// last).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stddef.h>

#include "base/global/CRntVector.h"
#include "game/UnkGuiRoot.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

namespace {

// A GUI object as the list orders it.
struct UnkGuiOrderedObject : UnkWeakTarget {
    u8 pad_0x8[0x130];
    s32 priority;
};
static_assert(__builtin_offsetof(UnkGuiOrderedObject, priority) == 0x138, "UnkGuiOrderedObject placeholder layout");

// A counted reference held for the duration of the call.
struct UnkHeldHandle {
    WeakHandle* handle;

    explicit UnkHeldHandle(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldHandle() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
};

struct UnkGuiOrderedNode {
    WeakHandle* handle = nullptr;
    UnkGuiOrderedNode* next;
    UnkGuiOrderedNode* prev;

    // A node outside any list, counting the handle.
    explicit UnkGuiOrderedNode(WeakHandle* h) {
        AssignRef(&handle, h);
        next = nullptr;
        prev = nullptr;
    }

    // Memory for a node, with the owning list's allocation flags and allocator.
    static void* operator new(size_t size, base::IAllocator* allocator, u32 flags) noexcept {
        return allocator->Allocate(size, 8, flags);
    }

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
};

struct UnkGuiOrderedList {
    void* vtable;
    u32 count;
    UnkGuiOrderedNode* head;
    UnkGuiOrderedNode* tail;
    u32 tag;
    base::IAllocator* allocator;

    void PushBack(WeakHandle* handle) {
        auto* node = new (allocator, tag) UnkGuiOrderedNode(handle);
        if (!node)
            return;
        if (count == 0) {
            head = tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
            count++;
        }
    }

    void InsertBefore(UnkGuiOrderedNode* at, WeakHandle* handle) {
        auto* node = new (allocator, tag) UnkGuiOrderedNode(handle);
        if (!node)
            return;
        UnkGuiOrderedNode* prev = at->prev;
        at->prev = node;
        node->next = at;
        node->prev = prev;
        (prev ? prev->next : head) = node;
        count++;
    }
};

struct UnkGuiRootOrderedView {
    u8 pad_0x0[0x1b8];
    UnkGuiOrderedList list;
};
static_assert(__builtin_offsetof(UnkGuiRootOrderedView, list) == 0x1b8, "UnkGuiRootOrderedView placeholder layout");

}  // namespace

void fn_71011b7514(UnkGuiRoot* root, UnkGuiDisplayObject* object) {
    UnkGuiRootOrderedView* self = reinterpret_cast<UnkGuiRootOrderedView*>(root);
    UnkGuiOrderedObject* target = reinterpret_cast<UnkGuiOrderedObject*>(object);
    UnkHeldHandle held(GetWeakHandle(target));

    UnkGuiOrderedNode* found = self->list.head;
    while (found && found->Target() != (held.handle ? held.handle->target : nullptr))
        found = found->next;
    if (found)
        return;

    s32 priority = target->priority;
    if (priority >= 0) {
        for (UnkGuiOrderedNode* node = self->list.head; node; node = node->next) {
            s32 other = static_cast<UnkGuiOrderedObject*>(node->handle->target)->priority;
            if (other < 0 || other >= priority) {
                self->list.InsertBefore(node, held.handle);
                return;
            }
        }
    }
    self->list.PushBack(held.handle);
}
