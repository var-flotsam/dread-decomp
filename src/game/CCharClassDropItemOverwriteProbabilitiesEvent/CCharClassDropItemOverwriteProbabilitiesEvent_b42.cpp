// CCharClassDropItemOverwriteProbabilitiesEvent's unit (tools/tu_map.py): its constructor, on the
// event base (fn_7100067ea4): the vtable, a cleared block, a copy of the empty string id
// (base::global::CStrId::Empty()), another cleared block, a second copy, the pair (0, 1), a third copy and an
// empty base::global::CRntVector (allocator flags 0xf).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/CCharClassDropItemOverwriteProbabilitiesEvent.h"
#include "types.h"

using base::global::CStrId;

struct UnkDropItemOverwriteEntry_b42a3;

struct UnkDropItemOverwriteProbabilitiesEvent_b42a3 {
    void* vtable;
    u8 unk_0x8[0x4];
    u32 field_0xc[18];
    CStrId id_0x58;
    u64 field_0x60[3];
    CStrId id_0x78;
    u32 field_0x80;
    u32 field_0x84;
    CStrId id_0x88;
    base::global::CRntVector<UnkDropItemOverwriteEntry_b42a3*> items;
};

void fn_7100cb81b4(UnkDropItemOverwriteProbabilitiesEvent_b42a3* self) {
    fn_7100067ea4(self);
    self->vtable = g_unk_7101aa5860 + 0x10;
    __builtin_memset(self->field_0xc, 0, sizeof(self->field_0xc));
    new (&self->id_0x58) CStrId(base::global::CStrId::Empty());
    __builtin_memset(self->field_0x60, 0, sizeof(self->field_0x60));
    new (&self->id_0x78) CStrId(base::global::CStrId::Empty());
    self->field_0x80 = 0;
    self->field_0x84 = 1;
    new (&self->id_0x88) CStrId(base::global::CStrId::Empty());
    new (&self->items) base::global::CRntVector<UnkDropItemOverwriteEntry_b42a3*>(0xf);
}
