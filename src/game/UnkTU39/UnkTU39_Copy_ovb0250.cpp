// Unit 39 of tools/tu_map.py (no reliable name): the copy constructor of the keyed list (vtable, count, head, tail,
// allocator and tag, then a deferred callback set at +0x30; nodes of {string id, float, float, next} from the
// allocator). Each node of the source is copied (its id shared, its first float taken) and appended; the
// callback set at +0x30 is then moved over by fn_710003017c (src/game/UnkTU39/UnkTU39_SetMove_ovb0250.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/NamedValues.h"
#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU39.h"

using base::DeferredCallback;
using base::DeferredSet;
using base::global::CStrId;

void MoveConstructFloatCallbackSet(DeferredSet<DeferredCallback<f32>>* self, DeferredSet<DeferredCallback<f32>>* other);

void fn_710002f588(void* dst, const void* src) {
    base::NamedValues* self = static_cast<base::NamedValues*>(dst);
    const base::NamedValues* other = static_cast<const base::NamedValues*>(src);
    self->count = 0;
    *reinterpret_cast<void***>(self) = &g_unk_7101a1a090[2];
    self->first = nullptr;
    self->last = nullptr;
    self->allocator = other->allocator;
    self->flags = other->flags;
    for (const base::NamedValues::Entry* n = other->first; n; n = n->next) {
        void* mem = self->allocator->Allocate(sizeof(base::NamedValues::Entry), 8, self->flags);
        if (!mem)
            continue;
        auto* node = static_cast<base::NamedValues::Entry*>(mem);
        new (&node->name) CStrId(n->name);
        node->value = n->value;
        node->next = nullptr;
        u32 new_count;
        if (self->count == 0) {
            self->first = node;
            self->last = node;
            new_count = 1;
        } else {
            base::NamedValues::Entry* last = self->last;
            last->next = node;
            node->next = nullptr;
            self->last = node;
            new_count = self->count + 1;
        }
        self->count = new_count;
    }
    MoveConstructFloatCallbackSet(&self->callbacks, const_cast<DeferredSet<DeferredCallback<f32>>*>(&other->callbacks));
}
