// Unit 364: tells a set's listeners, last to first, about an id-and-kind key, detaching those that answer
// true, then applies the removals and additions made meanwhile.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU364.h"
#include "types.h"

using base::global::CRntVector;

// A listener of a set: the set it is attached to and its callback with the callback's context.
struct UnkKeyListener_l288a0c {
    base::DeferredSet<UnkKeyListener_l288a0c>* owner;
    void* context;
    s32 (*callback)(void* context, UnkIdKindKey key);  // nonzero: detach the listener

    s32 Notify(UnkIdKindKey key) { return callback(context, key); }
};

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
    auto* self = static_cast<base::DeferredSet<UnkKeyListener_l288a0c>*>(set);
    self->locked = true;
    for (s32 i = self->items.count - 1; i >= 0; --i) {
        UnkKeyListener_l288a0c* listener = *fn_7100288c48(&self->items, i);
        if (listener->Notify(*key)) {
            listener->owner = nullptr;
            SwapRemove(self->items, i);
        }
    }
    self->locked = false;
    for (UnkKeyListener_l288a0c* const& listener : self->pending_remove)
        RemoveListener(self->items, listener);
    self->pending_remove.count = 0;
    for (UnkKeyListener_l288a0c* listener : self->pending_add)
        self->items.PushBack(listener);
    self->pending_add.count = 0;
}
