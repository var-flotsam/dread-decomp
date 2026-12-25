// CCharClassCapsuleUsableComponent's unit: the reflected class's construct-in-place slot (0x28 of
// src/reflection/CCharClassCapsuleUsableComponent.cpp), the shape of fn_7100254584
// (src/game/CActorComponentDef/CActorComponentDef_ReflCtor_b59.cpp): the base constructor (fn_7100a7ff04), the
// vtable, three string ids (+0x1d8, +0x1e0, +0x1e8) set to the empty id, then the object's own vtable slot 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

extern char g_unk_7101a90b30[];
void CCharClassElevatorUsableComponent_Construct(void* self);

struct UnkCapsuleUsableDef_A6_b63 {
    void* vtable;
    u8 pad_0x8[0x1d0];
    CStrId id_0x1d8;
    CStrId id_0x1e0;
    CStrId id_0x1e8;
};

static inline void CopyId_A6_b63(CStrId* id, StringPoolEntry* data) {
    id->data = data;
    if (&g_string_pool->empty != data)
        ++data->ref_count;
}

void fn_7100a79630(void* obj) {
    UnkCapsuleUsableDef_A6_b63* self = static_cast<UnkCapsuleUsableDef_A6_b63*>(obj);
    CCharClassElevatorUsableComponent_Construct(self);
    self->vtable = g_unk_7101a90b30 + 0x10;
    StringPoolEntry* empty = base::global::CStrId::Empty().data;
    CopyId_A6_b63(&self->id_0x1d8, empty);
    CopyId_A6_b63(&self->id_0x1e0, empty);
    CopyId_A6_b63(&self->id_0x1e8, empty);
    // The vtable is read back as any type could have changed it (after a count update).
    typedef void (*Slot)(void*);
    typedef Slot* VtablePtr;
    VtablePtr vtable = *reinterpret_cast<VtablePtr*>(self);
    vtable[3](self);
}
