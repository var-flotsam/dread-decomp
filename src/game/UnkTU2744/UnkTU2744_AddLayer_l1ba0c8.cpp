// Unit 2744 (gui/scripts/guimanager.lua): appends a default render layer under a string id key to the
// GUI's keyed layer array (growing it when full) and returns the new last entry.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkGuiRenderLayer;
void fn_71011f5abc(char* p0);
void fn_71011f5eb4(UnkGuiRenderLayer* self);

struct UnkGuiLayerSlot {
    CStrId id;
    u32 layer;
    u8 pad_0xc[0xc];
    char* item;
    bool attached;
    u8 pad_0x21[0x1f];
    u32 field_0x40;
};
static_assert(sizeof(UnkGuiLayerSlot) == 0x48, "UnkGuiLayerSlot layout");

using UnkGuiLayerSlotArrays = base::global::CRntSmallDictionary<CStrId, UnkGuiLayerSlot>;
void fn_71011bbb24(UnkGuiLayerSlotArrays* self, u32 capacity);

UnkGuiLayerSlot* fn_71011ba0c8(UnkGuiLayerSlotArrays* self, const CStrId* key) {
    alignas(8) char storage[sizeof(UnkGuiLayerSlot)];
    UnkGuiLayerSlot* layer = reinterpret_cast<UnkGuiLayerSlot*>(storage);
    fn_71011f5abc(storage);
    if (self->count == self->capacity)
        fn_71011bbb24(self, self->step + self->count);
    new (&self->keys[self->count]) CStrId(*key);
    new (&self->values[self->count]) UnkGuiLayerSlot(*layer);
    UnkGuiLayerSlot* data = self->values;
    u32 count = self->count + 1;
    data = self->values;
    self->count = count;
    UnkGuiLayerSlot* result = count ? data + count - 1 : data;
    fn_71011f5eb4(reinterpret_cast<UnkGuiRenderLayer*>(layer));
    return result;
}
