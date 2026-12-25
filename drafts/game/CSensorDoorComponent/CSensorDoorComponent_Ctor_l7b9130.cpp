// CSensorDoorComponent unit: constructor. Runs the component base constructor, sets the vtable and
// default field values, then the base object's default-value pass.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/math/CVector.h"
#include "game/CComponent.h"
#include "game/CSensorDoorComponent.h"
#include "types.h"

using base::math::CVector2D;

extern char g_unk_7101a70c00[];
extern const CVector2D g_unk_7101647778;

struct UnkSensorDoorCtor_l7b9130 {
    void* vtable;
    u8 pad_0x8[0x40];
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u32 field_0x54;
    void* field_0x58;
    u64 field_0x60;
    u64 field_0x68;
    u64 field_0x70;
    u32 field_0x78;
    u8 pad_0x7c[0x80];
    u32 field_0xfc;
    u16 field_0x100;
    u8 pad_0x102[6];
    void* field_0x108;
    u64 field_0x110;
    u32 field_0x118;
    u8 pad_0x11c[4];
    u64 field_0x120;
    u64 field_0x128;
    u64 field_0x130;
    u64 field_0x138;
    u64 field_0x140;
    u64 field_0x148;
    u64 field_0x150;
    u64 field_0x158;
    u64 field_0x160;
    u64 field_0x168;
    u64 field_0x170;
    void* field_0x178;
    u64 field_0x180;
    u32 field_0x188;
    u8 pad_0x18c[4];
    u64 field_0x190;
    u64 field_0x198;
    u64 field_0x1a0;
    u64 field_0x1a8;
    u64 field_0x1b0;
    u64 field_0x1b8;
    u64 field_0x1c0;
    u64 field_0x1c8;
    u64 field_0x1d0;
    u64 field_0x1d8;
    u64 field_0x1e0;
    u16 field_0x1e8;
    u8 pad_0x1ea[2];
    u32 field_0x1ec;
};
static_assert(__builtin_offsetof(UnkSensorDoorCtor_l7b9130, field_0x1ec) == 0x1ec, "layout");

void fn_71007b9130(UnkSensorDoorCtor_l7b9130* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a70a88 + 0x10;
    const u32* src = reinterpret_cast<const u32*>(&g_unk_7101647778);
    u32 a = src[0];
    u32 b = src[1];
    self->field_0xfc = 0x7fffffff;
    self->field_0x118 = 1;
    self->field_0x48 = a;
    self->field_0x50 = a;
    self->field_0x4c = b;
    self->field_0x54 = b;
    self->field_0x58 = g_unk_7101a70cb0 + 0x10;
    self->field_0x60 = 0;
    self->field_0x68 = 0;
    self->field_0x70 = 0;
    self->field_0x78 = 0;
    self->field_0x100 = 0;
    self->field_0x170 = 0;
    self->field_0x120 = 0;
    self->field_0x128 = 0;
    self->field_0x1ec = 0;
    self->field_0x160 = 0;
    self->field_0x168 = 0;
    self->field_0x1e0 = 0;
    self->field_0x150 = 0;
    self->field_0x158 = 0;
    self->field_0x140 = 0;
    self->field_0x148 = 0;
    self->field_0x188 = 2;
    self->field_0x1e8 = 0;
    self->field_0x130 = 0x100000002;
    self->field_0x138 = 0;
    self->field_0x190 = 0;
    self->field_0x198 = 0;
    self->field_0x1a0 = 0x100000002;
    self->field_0x1a8 = 0;
    self->field_0x1d0 = 0;
    self->field_0x1d8 = 0;
    self->field_0x1b0 = 0;
    self->field_0x1b8 = 0;
    self->field_0x1c0 = 0;
    self->field_0x1c8 = 0;
    self->field_0x108 = g_unk_7101a70c00 + 0x10;
    self->field_0x110 = 0;
    self->field_0x178 = g_unk_7101a70c00 + 0x10;
    self->field_0x180 = 0;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
