// UnkTU1442: constructor of an object built on the unit-1440 base; it clears its state, builds its
// payload and its two listener members.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/UnkTU1440.h"
#include "game/UnkTU1442.h"
#include "game/UnkTU376.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "types.h"

void fn_7100970518();

struct UnkCallbackLink_l969ff4 {
    void* vtable;
    void* target;
    void (*callback)();
    u64 field_0x18;
};

struct UnkSlotSet_l969ff4 {
    void* vtable;
    u32 field_0x8;
    u8 field_0xc;
    u8 pad_0xd[3];
    u32 field_0x10;
    u8 field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u8 field_0x24;
    u8 pad_0x25[3];
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u8 field_0x34;
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 field_0x3c;
    u8 field_0x3d;
    u8 field_0x3e;
    u8 field_0x3f;
    u8 field_0x40;
    u8 field_0x41;
    u8 pad_0x42[2];
    u32 field_0x44;
    u32 field_0x48;
    u32 field_0x4c;
    u8 field_0x50;
    u8 field_0x51;
    u8 field_0x52;
};

struct UnkObject_l969ff4 {
    void* vtable;
    u8 pad_0x8[0x81];
    u8 field_0x89;
    u8 pad_0x8a[2];
    u32 field_0x8c;
    u32 field_0x90;
    u32 field_0x94;
    u32 field_0x98;
    s32 field_0x9c;
    s32 field_0xa0;
    s32 field_0xa4;
    u8 field_0xa8;
    u8 pad_0xa9[3];
    f32 field_0xac;
    u32 field_0xb0[6];
    f32 field_0xc8;
    u32 field_0xcc[4];
    f32 field_0xdc;
    u32 field_0xe0[4];
    f32 field_0xf0;
    u32 field_0xf4[12];
    u8 field_0x124;
    u8 pad_0x125[3];
    u64 field_0x128;
    u32 field_0x130;
    u8 field_0x134;
    u8 field_0x135;
    u8 field_0x136;
    u8 field_0x137;
    u32 field_0x138;
    u8 field_0x13c;
    u8 pad_0x13d[3];
    u32 field_0x140;
    u8 pad_0x144[0xb48 - 0x144];
    u8 payload[0x100];
    u8 field_0xc48;
    u8 pad_0xc49[7];
    UnkCallbackLink_l969ff4 link;
    UnkSlotSet_l969ff4 slots;
};
static_assert(__builtin_offsetof(UnkObject_l969ff4, payload) == 0xb48, "");
static_assert(__builtin_offsetof(UnkObject_l969ff4, link) == 0xc50, "");
static_assert(__builtin_offsetof(UnkObject_l969ff4, slots) == 0xc70, "");

void fn_7100969ff4(UnkObject_l969ff4* self, u32 arg) {
    fn_7100969000((char*)self, arg);
    self->vtable = g_unk_7101a85218 + 2;
    self->field_0x89 = 1;
    self->field_0x8c = 0;
    self->field_0x90 = 0;
    self->field_0x94 = 0;
    self->field_0x98 = 0;
    self->field_0x9c = -1;
    self->field_0xa0 = -1;
    self->field_0xa4 = -1;
    self->field_0xa8 = 0;
    self->field_0xac = -1.0f;
    for (u32& v : self->field_0xb0)
        v = 0;
    self->field_0xc8 = -1.0f;
    for (u32& v : self->field_0xcc)
        v = 0;
    self->field_0xdc = -1.0f;
    for (u32& v : self->field_0xe0)
        v = 0;
    self->field_0xf0 = -1.0f;
    for (u32& v : self->field_0xf4)
        v = 0;
    self->field_0x124 = 0;
    self->field_0x128 = 0;
    self->field_0x130 = 0;
    self->field_0x134 = 0;
    self->field_0x135 = 0;
    self->field_0x136 = 0;
    self->field_0x137 = 0;
    self->field_0x138 = 0;
    self->field_0x13c = 0;
    self->field_0x140 = 0;
    fn_71002b57bc((UnkObject_0x100*)self->payload);
    self->field_0xc48 = 0;

    UnkCallbackLink_l969ff4& link = self->link;
    link.vtable = g_unk_7101a22d48 + 2;
    link.field_0x18 = 0;

    UnkSlotSet_l969ff4& slots = self->slots;
    slots.field_0xc = 0;
    slots.field_0x14 = 0;
    slots.field_0x18 = 0;
    slots.field_0x1c = 0;
    slots.field_0x20 = 0;
    slots.field_0x24 = 0;
    slots.field_0x28 = 0;
    slots.field_0x2c = 0;
    slots.field_0x30 = 0;
    slots.field_0x34 = 0;
    slots.vtable = g_unk_7101a24db8 + 2;
    slots.field_0x3d = 0;
    slots.field_0x3f = 0;
    slots.field_0x41 = 0;
    slots.field_0x44 = 0;
    slots.field_0x48 = 0;
    slots.field_0x4c = 0;
    slots.field_0x50 = 0;
    slots.field_0x52 = 0;
    slots.field_0x38 = 1;

    link.target = self;
    link.callback = fn_7100970518;
}
