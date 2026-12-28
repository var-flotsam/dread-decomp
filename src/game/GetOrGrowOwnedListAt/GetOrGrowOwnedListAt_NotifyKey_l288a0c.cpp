// Unit 364: tells a set's listeners, last to first, about an id-and-kind key, detaching those that answer
// true, then applies the removals and additions made meanwhile.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU364.h"
#include "types.h"

using base::global::CRntVector;

struct UnkKeyListeners_l288a0c;

// A listener of a set: the set it is attached to and its callback with the callback's context.
struct UnkKeyListener_l288a0c {
    UnkKeyListeners_l288a0c* owner;
    void* context;
    s32 (*callback)(void* context, UnkIdKindKey key);  // nonzero: detach the listener

    s32 Notify(UnkIdKindKey key) { return callback(context, key); }
};

// The set: its listeners, those added and removed while it notified them, and whether it is notifying.
struct UnkKeyListeners_l288a0c {
    CRntVector<UnkKeyListener_l288a0c*> listeners;
    CRntVector<UnkKeyListener_l288a0c*> added;
    CRntVector<UnkKeyListener_l288a0c*> removed;
    bool notifying;
};
static_assert(__builtin_offsetof(UnkKeyListeners_l288a0c, notifying) == 0x78, "");

// CRntVector::GrowAt, out of line for this element type.
UnkKeyListener_l288a0c** fn_7100288c48(CRntVector<UnkKeyListener_l288a0c*>* v, u32 i);

// Removes the element at `i`, moving the last one into its place.
static inline void SwapRemove(CRntVector<UnkKeyListener_l288a0c*>& v, u32 i) {
    if (i < v.count) {
        u32 last = v.count - 1;
        if (i < last)
            v.data[i] = v.data[last];
        v.count = last;
    }
}

// Removes the first occurrence of `listener`.
static inline void RemoveListener(CRntVector<UnkKeyListener_l288a0c*>& v, UnkKeyListener_l288a0c* const& listener) {
    for (u32 i = 0; i < v.count; ++i) {
        if (v.data[i] == listener) {
            SwapRemove(v, i);
            return;
        }
    }
}

void fn_7100288a0c(void* set, UnkIdKindKey* key) {
    UnkKeyListeners_l288a0c* self = static_cast<UnkKeyListeners_l288a0c*>(set);
    self->notifying = true;
    for (s32 i = self->listeners.count - 1; i >= 0; --i) {
        UnkKeyListener_l288a0c* listener = *fn_7100288c48(&self->listeners, i);
        if (listener->Notify(*key)) {
            listener->owner = nullptr;
            SwapRemove(self->listeners, i);
        }
    }
    self->notifying = false;
    for (UnkKeyListener_l288a0c* const& listener : self->removed)
        RemoveListener(self->listeners, listener);
    self->removed.count = 0;
    for (UnkKeyListener_l288a0c* listener : self->added)
        self->listeners.PushBack(listener);
    self->added.count = 0;
}
