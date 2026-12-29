// In the navmesh::CFixedDynamicSmartLinkRule unit: appends an entry (0x50 bytes) to an array
// (base/global/CRntVector.h's layout), growing it to the next multiple of the step through fn_7100272474
// first and moving the entry in (its inner array is taken over and the source's emptied).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/navmesh/CFixedDynamicSmartLinkRule.h"
#include "game/navmesh/UnkSmartLinkEntry.h"
#include "game/navmesh/UnkSmartLinkEntryArray.h"
#include "types.h"

void fn_7100273ad4(UnkSmartLinkEntryArray* self, UnkSmartLinkEntry* value) {
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (capacity <= n && self->step != 0)
        capacity = (n / self->step + 1) * self->step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_7100272474(self, capacity);
    new (&self->data[self->count]) UnkSmartLinkEntry(static_cast<UnkSmartLinkEntry&&>(*value));
    ++self->count;
}
