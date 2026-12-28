// In the navmesh::CFixedDynamicSmartLinkRule unit: appends an entry (0x50 bytes) to an array
// (base/global/CRntVector.h's layout), growing it to the next multiple of the step through fn_7100272474
// first and moving the entry in (its inner array is taken over and the source's emptied).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkNavRuleValues_A1_b75.h"
#include "game/navmesh/CFixedDynamicSmartLinkRule.h"
#include "types.h"

struct UnkSmartLinkEntry {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    base::global::CRntVector<navmesh::UnkNavRuleValue_A1_b75> field_0x10;
    navmesh::UnkNavRuleTail_A1_b75 field_0x38;

    UnkSmartLinkEntry(UnkSmartLinkEntry&& o)
        : field_0x0(o.field_0x0), field_0x4(o.field_0x4), field_0x8(o.field_0x8),
          field_0xc(o.field_0xc),
          field_0x10(static_cast<base::global::CRntVector<navmesh::UnkNavRuleValue_A1_b75>&&>(o.field_0x10)),
          field_0x38(o.field_0x38) {}
};

struct UnkSmartLinkEntryArray {
    UnkSmartLinkEntry* data;
    u32 count;
    u32 capacity;
    u32 step;
};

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
