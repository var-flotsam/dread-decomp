// Unit 265: sets up and renders the shadowmap point light pass of a light owner.
// Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/UnkTU177.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::global::CStrId;

struct UnkLightRange_l1e68fc {
    u8 pad_0x0[0x7c];
    f32 field_0x7c;  // 0x7c
    f32 field_0x80;  // 0x80
};

struct UnkLightSource_l1e68fc {
    u8 pad_0x0[0x78];
    UnkLightRange_l1e68fc* field_0x78;  // 0x78
};

struct UnkLightInfo_l1e68fc {
    u8 pad_0x0[0x70];
    u8 field_0x70;  // 0x70
};

struct UnkLightInfoFull_l1e68fc {
    u8 pad_0x0[0x70];
    u8 field_0x70;  // 0x70
    u8 pad_0x71[7];
    UnkLightRange_l1e68fc* field_0x78;  // 0x78
};

struct UnkLightBlock_l1e68fc {
    u32 field_0x0;  // 0x0
    u8 pad_0x4[0x84];
    void* field_0x88;  // 0x88
};

struct UnkLightOwner_l1e68fc {
    u8 pad_0x0[8];
    u8 field_0x8;  // 0x8
    u8 field_0x9;  // 0x9
    u8 pad_0xa[6];
    UnkLightInfoFull_l1e68fc* field_0x10;  // 0x10
    u8 pad_0x18[0x3c];
    u32 viewport_0x54[6];  // 0x54
    u8 pad_0x6c[0x44];
    void* field_0xb0;  // 0xb0
    u8 pad_0xb8[0x18];
    void* field_0xd0;  // 0xd0
    void* field_0xd8;  // 0xd8
    void* field_0xe0;  // 0xe0
    u32 field_0xe8;  // 0xe8
    u8 pad_0xec[0x1c];
    void* field_0x108;  // 0x108
    u32 field_0x110;  // 0x110
    u8 pad_0x114[0x1c];
    void* field_0x130;  // 0x130
    u32 field_0x138;  // 0x138
    u8 pad_0x13c[0x1c];
    void* field_0x158;  // 0x158
    u32 field_0x160;  // 0x160
    u8 pad_0x164[0x1c];
    UnkRenderTargetA1* target;  // 0x180
};
static_assert(__builtin_offsetof(UnkLightOwner_l1e68fc, target) == 0x180, "layout");
static_assert(__builtin_offsetof(UnkLightOwner_l1e68fc, field_0x160) == 0x160, "layout");

void fn_7100159530();
void fn_71001e6cf4(UnkLightOwner_l1e68fc* self);

void fn_71001e68fc(UnkLightOwner_l1e68fc* self, void* unused, void* unused2, const u32* viewport) {
    if (!fn_71001cb51c(self->target))
        return;
    if (!self->field_0x9 || !unused || !self->field_0x10 || self->field_0x10->field_0x70 || !self->field_0xb0)
        return;
    self->field_0x138 = 0;
    self->field_0xe8 = 0;
    self->field_0x160 = 0;
    self->field_0x110 = 0;
    fn_71001e6cf4(self);
    bool firstEmpty = true;
    self->field_0x8 = 1;
    if (self->field_0xe8 != 0 || self->field_0x138 != 0) {
        firstEmpty = false;
        self->field_0x8 = 0;
    }
    if (self->field_0x110 != 0 || self->field_0x160 != 0)
        self->field_0x8 = 0;
    else if (firstEmpty)
        return;
    for (int i = 0; i < 6; i++)
        self->viewport_0x54[i] = viewport[i];
    u32 width = self->viewport_0x54[2];
    u32 height = self->viewport_0x54[3];
    u32 half = width >> 1;
    UnkLightBlock_l1e68fc block;
    block.field_0x0 = 0;
    block.field_0x88 = self->field_0xb0;
    fn_71001d1ec8(self->target, 1.0f);
    fn_71001d1e78(self->target, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_71001cc550(self->target, 0, 1, 0);
    static CStrId s_name("Shadowmap PointLight", true);
    fn_71001cdd6c(self->target, CStrId(s_name));
    fn_71001cdba4(self->target, &block);
    fn_71001cdd74(self->target, self->viewport_0x54);
    fn_71001cc570(self->target);
    fn_71001d0b70(self->target, self->field_0xe0, self->field_0xe8, 0x22, -1);
    fn_71001d1880(self->target, self->field_0x130, self->field_0x138, 0);
    fn_7100159490(0, 0, half, height, 0.0f, 1.0f);
    f32 a = 5.0f;
    f32 b;
    {
        UnkLightRange_l1e68fc* r = self->field_0x10->field_0x78;
        f32 lo = r->field_0x7c;
        f32 hi = r->field_0x80;
        b = lo < hi ? hi : lo + 0.001f;
    }
    fn_71001cb604(self->target, 5, &a, &b, nullptr, nullptr);
    fn_71001d44bc(self->target, self->field_0xd0);
    fn_71001cde84(self->target, 1, true, true);
    fn_7100159530();
    fn_71001d0ae4(self->target);
    fn_71001d0b70(self->target, self->field_0x108, self->field_0x110, 0x22, -1);
    fn_71001d1880(self->target, self->field_0x158, self->field_0x160, 0);
    fn_7100159490(half, 0, half, height, 0.0f, 1.0f);
    {
        UnkLightRange_l1e68fc* r = self->field_0x10->field_0x78;
        f32 lo = r->field_0x7c;
        f32 hi = r->field_0x80;
        a = 5.0f;
        b = lo < hi ? hi : lo + 0.001f;
    }
    fn_71001cb604(self->target, 5, &a, &b, nullptr, nullptr);
    fn_71001d44bc(self->target, self->field_0xd8);
    fn_71001cde84(self->target, 1, true, true);
    fn_7100159530();
    fn_71001d0ae4(self->target);
    fn_71001cde48(self->target);
    fn_71001cdd18(self->target);
    fn_71001cdd70(self->target);
}
