// CMovementComponent unit: constructor of the movement component state (base, zeroed vectors, unit frames,
// a 0x5c record, then the virtual at +0x220). Names and layouts are placeholders.
#include "base/UnkInitRecord_0x5c.h"
#include "game/CComponent.h"
#include "types.h"

extern void* g_unk_7101cb09f8[];

struct UnkMoveState_l0d0754;

struct UnkMoveVtbl_l0d0754 {
    u8 pad_0x0[0x220];
    void (*vf_0x220)(UnkMoveState_l0d0754* self);
};

struct UnkMoveState_l0d0754 {
    UnkMoveVtbl_l0d0754* vtable;  // 0x0
    u8 pad_0x8[0x38];
    f32 frame[15];  // 0x40: five (x, y, z) triples
    f32 field_0x7c;
    f32 field_0x80;
    u32 field_0x84[6];  // 0x84
    u8 record[0x5c];    // 0x9c
    u8 field_0xf8;
    u8 field_0xf9;
    u8 field_0xfa;
    u8 pad_0xfb;
    u32 field_0xfc[2];
    u8 field_0x104;
    u8 pad_0x105[7];
    u32 field_0x10c[3];
    u32 field_0x118;
    u32 field_0x11c[8];
    u32 field_0x13c[0x2c];  // up to 0x1ec
};

void fn_71010d0754(UnkMoveState_l0d0754* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    for (f32& v : self->frame)
        v = 0.0f;
    self->vtable = reinterpret_cast<UnkMoveVtbl_l0d0754*>(g_unk_7101cb09f8 + 2);
    for (u32& v : self->field_0x84)
        v = 0;
    fn_7100025624(self->record);
    for (u32& v : self->field_0x10c)
        v = 0;
    self->field_0x118 = 0;
    for (u32& v : self->field_0x11c)
        v = 0;
    for (u32& v : self->field_0x13c)
        v = 0;
    self->frame[0] = 1.0f;
    self->frame[3] = 1.0f;
    self->frame[6] = 1.0f;
    self->frame[9] = 1.0f;
    self->frame[12] = 1.0f;
    self->field_0x7c = 0.0f;
    self->field_0x80 = 0.0f;
    self->field_0xfa = 0;
    self->field_0xf8 = 1;
    self->field_0xf9 = 0;
    self->field_0x104 = 1;
    self->vtable->vf_0x220(self);
}
