// Unit 2744 (gui/scripts/guimanager.lua): the GUI root sends an event to its target object in three
// phases, down through the target's ancestors, to the target, then back up when the event bubbles.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkGuiRoot.h"
#include "types.h"

struct UnkGuiDispatchEvent_l1b6e0c;

struct UnkGuiEventTarget_l1b6e0c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void HandleEvent(UnkGuiDispatchEvent_l1b6e0c* event);  // vf_0xb8

    u8 pad_0x8[0x118];
    UnkGuiEventTarget_l1b6e0c* parent;
};
static_assert(__builtin_offsetof(UnkGuiEventTarget_l1b6e0c, parent) == 0x120, "UnkGuiEventTarget_l1b6e0c layout");

struct UnkGuiEventHandle_l1b6e0c {
    u8 pad_0x0[0x10];
    UnkGuiEventTarget_l1b6e0c* target;
};

// The event as the root reads it (UnkGuiEvent): its target's handle, its flags and the phase it is in.
struct UnkGuiDispatchEvent_l1b6e0c {
    UnkGuiEventHandle_l1b6e0c* handle;
    u8 pad_0x8[0x11];
    bool bubbles;
    bool stopped;
    u8 pad_0x1b[5];
    u64 phase;

    UnkGuiEventTarget_l1b6e0c* Target() const { return handle ? handle->target : nullptr; }
};
static_assert(__builtin_offsetof(UnkGuiDispatchEvent_l1b6e0c, phase) == 0x20, "UnkGuiDispatchEvent_l1b6e0c layout");

struct UnkGuiPathNode_l1b6e0c {
    UnkGuiEventTarget_l1b6e0c* value;
    UnkGuiPathNode_l1b6e0c* next;
    UnkGuiPathNode_l1b6e0c* prev;
};

// The root's list of the target's ancestors, outermost first.
struct UnkGuiPathList_l1b6e0c {
    u32 count;
    UnkGuiPathNode_l1b6e0c* head;
    UnkGuiPathNode_l1b6e0c* tail;
    u32 flags;
    base::IAllocator* allocator;

    void Clear() {
        for (UnkGuiPathNode_l1b6e0c* node = head; node;) {
            UnkGuiPathNode_l1b6e0c* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    void PushFront(UnkGuiEventTarget_l1b6e0c* value) {
        auto* node = static_cast<UnkGuiPathNode_l1b6e0c*>(allocator->Allocate(sizeof(UnkGuiPathNode_l1b6e0c), 8, flags));
        if (!node)
            return;
        node->value = value;
        node->next = nullptr;
        node->prev = nullptr;
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            head->prev = node;
            node->next = head;
            head = node;
            ++count;
        }
    }
};

struct UnkGuiDispatchRoot_l1b6e0c {
    u8 pad_0x0[0xdc0];
    UnkGuiPathList_l1b6e0c path;
};
static_assert(__builtin_offsetof(UnkGuiDispatchRoot_l1b6e0c, path) == 0xdc0, "UnkGuiDispatchRoot_l1b6e0c layout");

// CLEANUP(steering): an empty barrier ahead of the capture loop: the loop's head (the handle test) stays at its top
void fn_71011b6e0c(UnkGuiRoot* root, UnkGuiEvent* message) {
    auto* event = reinterpret_cast<UnkGuiDispatchEvent_l1b6e0c*>(message);
    if (!event->Target())
        return;

    UnkGuiPathList_l1b6e0c& path = reinterpret_cast<UnkGuiDispatchRoot_l1b6e0c*>(root)->path;
    path.Clear();
    for (UnkGuiEventTarget_l1b6e0c* object = event->handle->target->parent; object; object = object->parent)
        path.PushFront(object);

    event->phase = 1;
    bool stopped = event->stopped;
    if (!stopped) {
        // barrier: the loop's handle test stays at its top
        asm("");
        for (UnkGuiPathNode_l1b6e0c* node = path.head; !stopped && event->Target() && node; node = node->next) {
            node->value->HandleEvent(event);
            stopped = event->stopped;
        }
    }

    if (event->Target() && !stopped) {
        event->phase = 2;
        event->handle->target->HandleEvent(event);
    }

    if (event->Target() && !event->stopped && event->bubbles) {
        event->phase = 4;
        for (UnkGuiPathNode_l1b6e0c* node = path.tail; !event->stopped && event->Target() && node; node = node->prev)
            node->value->HandleEvent(event);
    }
}
