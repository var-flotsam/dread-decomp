// CMovementComponent unit: the movement component's constructor. Runs the component base constructor, sets the
// vtable, zeroes the state, builds the record at +0x9c, sets the unit basis and defaults, calls its vtable slot
// 0x44, then jumps to its slot 3. Names and layouts are placeholders.
#include "base/UnkInitRecord_0x5c.h"
#include "game/CComponent.h"
#include "types.h"

extern char g_unk_7101cb09f8[];

struct UnkMovementCtor_l0d482c;

struct UnkMovementCtorVt_l0d482c {
    void (*slot_3)(UnkMovementCtor_l0d482c*);  // 0x18
    u8 pad_0x20[0x200];
    void (*slot_0x44)(UnkMovementCtor_l0d482c*);  // 0x220
};

struct UnkMovementCtor_l0d482c {
    UnkMovementCtorVt_l0d482c* vt;  // 0x0
    u8 pad_0x8[0x38];
    f32 basis[14];  // 0x40
    u32 field_0x78;
    u32 field_0x7c[2];
    u32 field_0x84[6];
    u8 record[0x5c];  // 0x9c
    u8 flag_0xf8;
    u8 flag_0xf9;
    u8 flag_0xfa;
    u8 pad_0xfb;
    u32 field_0xfc[2];
    u8 field_0x104;
    u8 pad_0x105[3];
    f32 distance;  // 0x108
    u32 zone_0x10c[12];
    u8 pad_0x13c[0x28];
    u8 pad_0x164[0xc];
    u16 field_0x170;
    u8 pad_0x172[2];
    u32 field_0x174[4];
    u32 field_0x184;
    u32 field_0x188;
    u32 field_0x18c[12];
    u8 pad_0x1bc[4];
    u16 field_0x1c0;
    u8 pad_0x1c2[2];
    u32 field_0x1c4[2];
    u32 field_0x1cc[2];
    u8 field_0x1d4;
    u8 pad_0x1d5[3];
    u32 field_0x1d8[2];
    u32 field_0x1e0;
    u8 field_0x1e4[13];
    u8 pad_0x1f1[0xf];
    u64 field_0x200;
    u64 field_0x208;
    u64 field_0x210;
    u64 field_0x218;
    f32 field_0x220[2];
    f32 field_0x228[2];
};

static_assert(__builtin_offsetof(UnkMovementCtor_l0d482c, field_0x1e4) == 0x1e4, "layout");

void fn_71010d482c(UnkMovementCtor_l0d482c* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vt = reinterpret_cast<UnkMovementCtorVt_l0d482c*>(g_unk_7101cb09f8 + 0x10);
    for (f32& v : self->basis) v = 0;
    self->field_0x78 = 0;
    for (u32& v : self->field_0x84) v = 0;
    fn_7100025624(self->record);
    self->zone_0x10c[0] = self->zone_0x10c[1] = 0;
    self->zone_0x10c[2] = 0;
    for (int i = 4; i < 10; i++) self->zone_0x10c[i] = 0;
    self->zone_0x10c[11] = 0xffffffff;
    for (int i = 0; i < 10; i++) ((u32*)self->pad_0x13c)[i] = 0;
    self->field_0x170 = 0;
    for (u32& v : self->field_0x174) v = 0;
    self->field_0x184 = 0;
    self->field_0x188 = 0xffffffff;
    for (u32& v : self->field_0x18c) v = 0;
    self->field_0x1c0 = 0;
    self->field_0x1d4 = 0;
    for (u8& v : self->field_0x1e4) v = 0;
    self->field_0x220[0] = self->field_0x220[1] = 1.0f;
    self->field_0x228[0] = 1.0f;
    self->field_0x228[1] = 0;
    self->field_0x218 = 0;
    self->field_0x208 = 0;
    self->field_0x200 = 0;
    self->field_0x210 = 0;
    self->field_0x78 = 0;
    self->basis[9] = 1.0f;
    self->basis[12] = 1.0f;
    self->field_0x7c[0] = self->field_0x7c[1] = 0;
    self->field_0x1d8[0] = self->field_0x1d8[1] = 0;
    self->field_0x1e0 = 0;
    self->flag_0xfa = 0;
    self->field_0xfc[0] = self->field_0xfc[1] = 0;
    self->basis[6] = 1.0f;
    self->basis[0] = self->basis[3] = 1.0f;
    self->flag_0xf8 = 1;
    self->flag_0xf9 = 0;
    self->field_0x104 = 1;
    for (int i = 0; i < 4; i++) self->zone_0x10c[i] = 0;
    self->vt->slot_0x44(self);
    self->distance = 2200.0f;
    self->field_0x1c4[0] = self->field_0x1c4[1] = 0;
    self->field_0x1cc[0] = 0;
    self->vt->slot_3(self);
}
