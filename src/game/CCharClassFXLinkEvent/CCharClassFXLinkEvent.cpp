// A constructor in CCharClassFXLinkEvent's unit: runs the base constructor (fn_7100067ea4), sets
// the vtable, builds the string id at +0x10 from "" and makes the ids at +0x20 and +0x40 the empty
// string (creating the pool first when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkFXLinkEvent {
    void** vtable;
    u8 unk_0x8[0x8];
    CStrId sName;
    u8 unk_0x18[0x8];
    StringPoolEntry* field_0x20;
    u8 unk_0x28[0x18];
    base::global::CStrId field_0x40;
};

extern void* g_unk_7101aa0f58[];

void fn_7100bb2894(UnkFXLinkEvent* self) {
    fn_7100067ea4(self);
    self->vtable = g_unk_7101aa0f58 + 2;
    new (&self->sName) CStrId("", true);
    self->field_0x20 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x20 = &g_string_pool->empty;
    self->field_0x40.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x40.data = &g_string_pool->empty;
}
