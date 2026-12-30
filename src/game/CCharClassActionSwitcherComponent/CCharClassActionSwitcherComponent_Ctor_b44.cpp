// CCharClassActionSwitcherComponent (tools/tu_map.py; the name from reflection): the constructor.
// The object is cleared first, then the base constructor fn_71011acd10 runs; the vtable, two copies
// of the empty string id (base::global::CStrId::Empty(), the id and the pool's empty one read once, as in
// src/game/CBarelyFrozenIceInfo/CBarelyFrozenIceInfo_Ctor_b44.cpp) at +0x58 and +0x60, a cleared
// half-word at +0x68, then the vtable's slot at +0x18 on itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkCharClassComponent_71011acd10.h"
#include "types.h"

using base::global::StringPoolEntry;

extern void* g_unk_7101a7aa50[];  // the class's vtable

struct UnkActivatableDef_b44a2 : UnkCharClassComponent_71011acd10 {};

struct UnkActionSwitcherDef_b44a2 : UnkActivatableDef_b44a2 {
    StringPoolEntry* field_0x58;  // CStrId
    StringPoolEntry* field_0x60;  // CStrId
    u16 field_0x68;
};

void fn_7100877574(UnkActionSwitcherDef_b44a2* self) {
    new (static_cast<UnkActivatableDef_b44a2*>(self)) UnkActivatableDef_b44a2();
    self->vtable = g_unk_7101a7aa50 + 2;
    StringPoolEntry* id = base::global::CStrId::Empty().data;
    self->field_0x58 = id;
    bool counted = &g_string_pool->empty != id;
    if (counted)
        ++id->ref_count;
    self->field_0x60 = id;
    if (counted)
        ++id->ref_count;
    self->field_0x68 = 0;
    reinterpret_cast<void (*)(UnkActionSwitcherDef_b44a2*)>(self->vtable[3])(self);
}
