// CCharClassStaticLUACallback2Event's unit (tools/tu_map.py): its constructor, on the event base
// (fn_7100067ea4): the vtable, a string id built from "" and two copies of the empty string id
// (base::global::CStrId::Empty()).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "types.h"

using base::global::CStrId;

extern char g_unk_7101aa6440[];

struct UnkStaticLUACallback2Event_b42a3 {
    void* vtable;
    u8 unk_0x8[0x8];
    CStrId id_0x10;
    CStrId id_0x18;
    CStrId id_0x20;
};

void fn_7100ce0a0c(UnkStaticLUACallback2Event_b42a3* self) {
    fn_7100067ea4(self);
    self->vtable = g_unk_7101aa6440 + 0x10;
    new (&self->id_0x10) CStrId("", true);
    new (&self->id_0x18) CStrId(base::global::CStrId::Empty());
    new (&self->id_0x20) CStrId(base::global::CStrId::Empty());
}
