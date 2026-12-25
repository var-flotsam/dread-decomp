// The constructors of CCharClassFXSetMaterialPropertyEvent's and
// CCharClassFXSetMaterialPropertyTransitionEvent's units (the same shape as fn_7100136ecc,
// src/base/tunable/CTunable/fn_7100138090.cpp): the base constructor (fn_7100067ea4), the vtable,
// two string ids built from "" and the value fields, with a float of 1 at +0x38 or +0x3c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/CEvent.h"
#include "game/UnkTU0.h"
#include "types.h"

struct UnkFXMaterialEvent {
    void** vtable;
    u8 unk_0x8[0x8];
    u64 id_0x10;
    u64 id_0x18;
    u32 field_0x20;
    u32 field_0x24;
    u64 field_0x28;
    u64 field_0x30;
    f32 field_0x38;
    f32 field_0x3c;
};

extern void* g_unk_7101aa5b60[];
extern void* g_unk_7101aa5b90[];

inline void InitFXMaterialEvent(UnkFXMaterialEvent* self, void** vtable) {
    fn_7100067ea4(self);
    self->vtable = vtable + 2;
    CStrId_Construct(&self->id_0x10, "", true);
    CStrId_Construct(&self->id_0x18, "", true);
    self->field_0x20 = 0;
    self->field_0x24 = 1;
    self->field_0x28 = 0;
    self->field_0x30 = 0;
}

void fn_7100cc06e0(UnkFXMaterialEvent* self) {
    InitFXMaterialEvent(self, g_unk_7101aa5b60);
    self->field_0x38 = 1.0f;
}

void fn_7100cc1c80(UnkFXMaterialEvent* self) {
    InitFXMaterialEvent(self, g_unk_7101aa5b90);
    self->field_0x3c = 1.0f;
}
