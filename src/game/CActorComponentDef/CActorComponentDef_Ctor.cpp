// From unit 343 (CActorComponentDef): a constructor over the base fn_7100023838 builds (vtable
// g_unk_7101a20ba8 + 0x10): two string ids copied from the empty id base::global::CStrId::Empty(), a cleared word
// at 0x18, the bytes 0x20 and 0x21 set and a cleared pointer at 0x28.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/global/CStrId.h"
#include "game/CActorComponentDef.h"
#include "reflected/CActorComponentDef.h"
#include "types.h"

using base::global::CStrId;

struct UnkComponentDefEntry;

using base::global::StringPoolEntry;

// A string id copied from a known data pointer: both copies take the empty id's data, read once.
static inline void CopyId(CStrId* id, StringPoolEntry* data) {
    id->data = data;
    if (&g_string_pool->empty != data)
        ++data->ref_count;
}

void fn_71002536b0(UnkComponentDefEntry* self_) {
    auto* self = reinterpret_cast<CActorComponentDef*>(self_);
    fn_7100023838(self);
    *reinterpret_cast<void**>(self) = g_unk_7101a20ba8 + 0x10;
    StringPoolEntry* empty = base::global::CStrId::Empty().data;
    CopyId(&self->name, empty);
    CopyId(&self->type, empty);
    self->priority = 0;
    self->updates_per_second = 0;
    self->bStartEnabled = true;
    self->field_0x21 = true;
    self->owner = nullptr;
}
