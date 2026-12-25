// Unit 39 of tools/tu_map.py (no reliable name): the move of a deferred callback set (the one the keyed lists
// keep at +0x30). The new set gets three arrays (growth step 10, flags 0xf) and the lock flag; the old set's
// callbacks are re-owned by the new one and appended to its items; the old set's counts are cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"

using base::DeferredCallback;
using base::DeferredSet;
using base::global::CRntVector;

void MoveConstructFloatCallbackSet(DeferredSet<DeferredCallback<f32>>* self, DeferredSet<DeferredCallback<f32>>* other) {
    new (&self->items) CRntVector<DeferredCallback<f32>*>(0xf);
    new (&self->pending_add) CRntVector<DeferredCallback<f32>*>(0xf);
    new (&self->pending_remove) CRntVector<DeferredCallback<f32>*>(0xf);
    self->locked = other->locked;
    for (DeferredCallback<f32>**it = other->items.data, **end = it + other->items.count; it != end; ++it) {
        DeferredCallback<f32>* cb = *it;
        cb->owner = self;
        self->items.PushBack(cb);
    }
    other->items.count = 0;
    other->pending_add.count = 0;
    other->pending_remove.count = 0;
}
