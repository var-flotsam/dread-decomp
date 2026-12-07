// CElectrifyingAreaComponent unit: constructor; component base constructor, vtable, cleared fields,
// two small containers at +0x80 and +0xc8, then the post-construction virtual call (slot 3).
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CComponent.h"
#include "types.h"

struct UnkStateObject;
extern void* g_unk_7101a72010[];

#pragma pack(push, 4)
struct UnkElectrifyingAreaComponent {
    void** vtable;
    u8 pad_0x8[0x35];
    bool field_0x3d;
    u8 pad_0x3e[2];
    f32 field_0x40;
    u64 field_0x44;
    u64 field_0x4c;
    u64 field_0x54;
    u64 field_0x5c;
    u64 field_0x64;
    u64 field_0x6c;
    u64 field_0x74;
    f32 field_0x7c;
    u64 field_0x80;
    u64 field_0x88;
    u32 field_0x90;
    bool field_0x94;
    u32 field_0x98;
    base::IAllocator* field_0xa0;
    u32 field_0xa8;
    u16 field_0xac;
    u64 field_0xb0;
    u64 field_0xb8;
    u32 field_0xc0;
    u64 field_0xc8;
    u64 field_0xd0;
    u32 field_0xd8;
    bool field_0xdc;
    u32 field_0xe0;
    base::IAllocator* field_0xe8;
    u32 field_0xf0;
    u16 field_0xf4;
    u64 field_0xf8;
    u64 field_0x100;
    u32 field_0x108;
    u32 field_0x110;
};

#pragma pack(pop)

void fn_71007d2e38(UnkElectrifyingAreaComponent* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->field_0x3d = false;
    self->field_0x4c = 0;
    self->field_0x5c = 0;
    self->field_0x44 = 0;
    self->field_0x54 = 0x3f800000;
    self->field_0x64 = 0x3f80000000000000;
    self->field_0x74 = 0;
    self->vtable = g_unk_7101a72010 + 2;
    self->field_0x6c = 0;
    self->field_0x7c = 1.0f;
    self->field_0x40 = 1.0f;
    self->field_0x90 = 10;
    self->field_0x94 = true;
    self->field_0x98 = 7;
    self->field_0x80 = 0;
    self->field_0x88 = 0;
    self->field_0xa0 = GetDefaultAllocator();
    self->field_0xa8 = 0;
    self->field_0xac = 0x100;
    self->field_0xc0 = 0;
    self->field_0xd8 = 10;
    self->field_0xdc = true;
    self->field_0xe0 = 7;
    self->field_0xb0 = 0x7f7fffff7f7fffffULL;
    self->field_0xb8 = 0xff7fffff7f7fffffULL;
    self->field_0xc8 = 0;
    self->field_0xd0 = 0;
    self->field_0xe8 = GetDefaultAllocator();
    self->field_0xf0 = 0;
    self->field_0xf4 = 0x100;
    self->field_0x108 = 0;
    self->field_0x110 = 0;
    self->field_0xf8 = 0x7f7fffff7f7fffffULL;
    self->field_0x100 = 0xff7fffff7f7fffffULL;
    reinterpret_cast<void (*)(UnkElectrifyingAreaComponent*)>(self->vtable[3])(self);
}
