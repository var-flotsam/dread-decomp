// Unit 2744 (gui/scripts/guimanager.lua): a keyed array of the GUI's render layers grows to a new
// capacity; the layers are copied over and released, the keys moved.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkGuiLayerSlot.h"
#include "game/UnkTU2754.h"
#include "types.h"

using base::global::CStrId;

struct UnkGuiRenderLayer;

static_assert(sizeof(UnkGuiLayerSlot) == 0x48, "UnkGuiLayerSlot layout");

using UnkGuiLayerSlotArrays = base::global::CRntSmallDictionary<CStrId, UnkGuiLayerSlot>;

void fn_71011bbb24(UnkGuiLayerSlotArrays* self, u32 capacity) {
    if (self->capacity >= capacity)
        return;
    UnkGuiLayerSlot* values = static_cast<UnkGuiLayerSlot*>(
        self->allocator->Allocate((u64)capacity * sizeof(UnkGuiLayerSlot), 8, self->flags));
    CStrId* keys = static_cast<CStrId*>(self->allocator->Allocate((u64)capacity * sizeof(CStrId), 8, self->flags));
    if (self->values) {
        UnkGuiLayerSlot* src = self->values;
        UnkGuiLayerSlot* dst = values;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
            new (dst) UnkGuiLayerSlot(*src);
            fn_71011f5eb4(reinterpret_cast<UnkGuiRenderLayer*>(src));
        }
        self->allocator->Free(self->values);
    }
    if (self->keys) {
        CStrId* src = self->keys;
        CStrId* dst = keys;
        for (u32 i = 0; i < self->count; ++i, ++src, ++dst) {
            dst->data = src->data;
            src->data = &g_string_pool->empty;
            src->Reset();
        }
        self->allocator->Free(self->keys);
    }
    self->values = values;
    self->keys = keys;
    self->capacity = capacity;
}
