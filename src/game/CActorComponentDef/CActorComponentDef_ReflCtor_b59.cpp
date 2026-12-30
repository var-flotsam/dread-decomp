// From unit 343 (CActorComponentDef): the reflected class's construct-in-place slot (0x28 of
// src/reflection/CActorComponentDef.cpp): the constructor CActorComponentDef_Ctor.cpp matches
// (fn_71002536b0, inlined here), then the object's own vtable slot 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/global/CStrId.h"
#include "game/CActorComponentDef.h"
#include "reflected/CActorComponentDef.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

static inline void CopyId(CStrId* id, StringPoolEntry* data) {
    id->data = data;
    if (&g_string_pool->empty != data)
        ++data->ref_count;
}

void fn_7100254584(void* obj) {
    auto* self = static_cast<CActorComponentDef*>(obj);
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
    // The vtable is read back as any type could have changed it (after a count update).
    typedef void (*Slot)(void*);
    typedef Slot* VtablePtr;
    VtablePtr vtable = *reinterpret_cast<VtablePtr*>(self);
    vtable[3](self);
}
