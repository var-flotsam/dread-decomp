// CElectrifyingAreaComponent unit: constructor; component base constructor, vtable, identity matrix at
// +0x40, two small containers at +0x80 and +0xc8, then the post-construction virtual call (slot 3).
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CComponent.h"
#include "types.h"

struct UnkStateObject;
extern void* g_unk_7101a72010[];

struct UnkElectrifyingAreaContainer {
    u64 field_0x0;
    u64 field_0x8;
    u32 field_0x10;
    bool field_0x14;
    u32 field_0x18;
    base::IAllocator* field_0x20;
    u32 field_0x28;
    u16 field_0x2c;
    u64 field_0x30;
    u64 field_0x38;
    u32 field_0x40;

    UnkElectrifyingAreaContainer() {
        field_0x0 = 0;
        field_0x8 = 0;
        field_0x10 = 10;
        field_0x14 = true;
        field_0x18 = 7;
        field_0x20 = GetDefaultAllocator();
        field_0x28 = 0;
        field_0x2c = 0x100;
        field_0x30 = 0x7f7fffff7f7fffffULL;
        field_0x38 = 0xff7fffff7f7fffffULL;
        field_0x40 = 0;
    }
};

#pragma pack(push, 4)
struct UnkElectrifyingAreaComponent {
    void** vtable;
    u8 pad_0x8[0x35];
    bool field_0x3d;
    u8 pad_0x3e[2];
    f32 field_0x40[16];
    UnkElectrifyingAreaContainer field_0x80;
    UnkElectrifyingAreaContainer field_0xc8;
    u32 field_0x110;
};
#pragma pack(pop)

void fn_71007d2e38(UnkElectrifyingAreaComponent* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->field_0x3d = false;
    for (int i = 1; i < 15; i++)
        self->field_0x40[i] = 0.0f;
    self->field_0x40[15] = 1.0f;
    self->field_0x40[10] = 1.0f;
    self->field_0x40[5] = 1.0f;
    self->vtable = g_unk_7101a72010 + 2;
    self->field_0x40[0] = 1.0f;
    new (&self->field_0x80) UnkElectrifyingAreaContainer();
    new (&self->field_0xc8) UnkElectrifyingAreaContainer();
    self->field_0x110 = 0;
    reinterpret_cast<void (*)(UnkElectrifyingAreaComponent*)>(self->vtable[3])(self);
}
