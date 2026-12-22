// Unit 264: sets up and renders the shadowmap vector light pass of a light owner.
// Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::global::CStrId;

struct UnkLightBlock_l1e54e4 {
    u32 field_0x0;  // 0x0
    u8 pad_0x4[0x84];
    void* field_0x88;  // 0x88
};

struct UnkLightOwner_l1e54e4 {
    u8 pad_0x0[8];
    u8 field_0x8;  // 0x8
    u8 field_0x9;  // 0x9
    void* field_0x10;  // 0x10
    u8 pad_0x18[0x3c];
    u32 viewport_0x54[6];  // 0x54
    u8 pad_0x6c[0x44];
    void* field_0xb0;  // 0xb0
    u8 pad_0xb8[0x18];
    void* field_0xd0;  // 0xd0
    void* field_0xd8;  // 0xd8
    u32 field_0xe0;  // 0xe0
    u8 pad_0xe4[0x1c];
    void* field_0x100;  // 0x100
    u32 field_0x108;  // 0x108
    u8 pad_0x10c[0x1c];
    UnkRenderTargetA1* target;  // 0x128
};
static_assert(__builtin_offsetof(UnkLightOwner_l1e54e4, target) == 0x128, "layout");
static_assert(__builtin_offsetof(UnkLightOwner_l1e54e4, field_0xb0) == 0xb0, "layout");

void fn_71001e5794(UnkLightOwner_l1e54e4* self, void* data);

void fn_71001e54e4(UnkLightOwner_l1e54e4* self, void* data, void* unused, const u32* viewport) {
    if (!fn_71001cb51c(self->target))
        return;
    if (!self->field_0x9 || !data ||!self->field_0x10 || !self->field_0xb0)
        return;
    self->field_0x108 = 0;
    self->field_0xe0 = 0;
    fn_71001e5794(self, data);
    if (self->field_0xe0 == 0 && self->field_0x108 == 0) {
        self->field_0x8 = 1;
        return;
    }
    self->field_0x8 = 0;
    for (int i = 0; i < 6; i++)
        self->viewport_0x54[i] = viewport[i];
    UnkLightBlock_l1e54e4 block;
    block.field_0x0 = 0;
    block.field_0x88 = self->field_0xb0;
    fn_71001d1ec8(self->target, 1.0f);
    fn_71001d1e78(self->target, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_71001cc550(self->target, 0, 1, 0);
    static CStrId s_name("Shadowmap VectorLight", true);
    fn_71001cdd6c(self->target, CStrId(s_name));
    fn_71001cdba4(self->target, &block);
    fn_71001cdd74(self->target, self->viewport_0x54);
    fn_71001cc570(self->target);
    fn_71001d0b70(self->target, self->field_0xd8, self->field_0xe0, 0x22, -1);
    fn_71001d1880(self->target, self->field_0x100, self->field_0x108, 0);
    fn_71001cb604(self->target, 3, nullptr, nullptr, nullptr, nullptr);
    fn_71001d44bc(self->target, self->field_0xd0);
    fn_71001cde84(self->target, 1, true, true);
    fn_71001cde48(self->target);
    fn_71001cdd18(self->target);
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
    fn_71001d0ae4(self->target);
    fn_71001cdd70(self->target);
}
