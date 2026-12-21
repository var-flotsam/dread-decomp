// Unit 264 (render passes): starts the "Shadowmap VectorLight" pass of an owner: copies the light's 24 bytes, binds
// the target's lists and blocks and runs a fixed run of its methods. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkRenderTargetA1;
struct UnkLightOwner_l1e54e4;

void fn_71001d0b70(UnkRenderTargetA1* target, void* p, u32 n, s32 a, s32 b);
void fn_71001d44bc(UnkRenderTargetA1* target, void* a);
void fn_71001e5794(UnkLightOwner_l1e54e4* self, void* a);

struct UnkLightData_l1e54e4 {
    u32 v[6];
};

struct UnkLightBlock_l1e54e4 {
    u32 field_0x0;
    u8 pad_0x4[0x84];
    void* field_0x88;
};

struct UnkLightOwner_l1e54e4 {
    u8 pad_0x0[0x8];
    u8 field_0x8;                  // 0x8
    u8 field_0x9;                  // 0x9
    void* field_0x10;              // 0x10
    u8 pad_0x18[0x3c];
    UnkLightData_l1e54e4 light;    // 0x54
    u8 pad_0x6c[0x44];
    void* field_0xb0;              // 0xb0
    u8 pad_0xb8[0x18];
    void* field_0xd0;              // 0xd0
    void* field_0xd8;              // 0xd8
    u32 count_0xe0;                // 0xe0
    u8 pad_0xe4[0x1c];
    void* field_0x100;             // 0x100
    u32 count_0x108;               // 0x108
    u8 pad_0x10c[0x1c];
    UnkRenderTargetA1* target;     // 0x128
};
static_assert(__builtin_offsetof(UnkLightOwner_l1e54e4, light) == 0x54, "layout");
static_assert(__builtin_offsetof(UnkLightOwner_l1e54e4, target) == 0x128, "layout");

void fn_71001e54e4(UnkLightOwner_l1e54e4* self, void* data, void* unused, const UnkLightData_l1e54e4* light) {
    if (!fn_71001cb51c(self->target) || !data || !self->field_0x9 || !self->field_0x10 || !self->field_0xb0)
        return;
    self->count_0x108 = 0;
    self->count_0xe0 = 0;
    fn_71001e5794(self, data);
    if (self->count_0xe0 == 0 && self->count_0x108 == 0) {
        self->field_0x8 = 1;
        return;
    }
    self->field_0x8 = 0;
    for (int i = 0; i < 6; i++)
        self->light.v[i] = light->v[i];
    UnkLightBlock_l1e54e4 block;
    block.field_0x0 = 0;
    block.field_0x88 = self->field_0xb0;
    fn_71001d1ec8(self->target, 1.0f);
    fn_71001d1e78(self->target, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_71001cc550(self->target, 0, 1, 0);
    static base::global::CStrId s_name("Shadowmap VectorLight", true);
    fn_71001cdd6c(self->target, base::global::CStrId(s_name));
    fn_71001cdba4(self->target, &block);
    fn_71001cdd74(self->target, &self->light);
    fn_71001cc570(self->target);
    fn_71001d0b70(self->target, self->field_0xd8, self->count_0xe0, 0x22, -1);
    fn_71001d1880(self->target, self->field_0x100, self->count_0x108, 0);
    fn_71001cb604(self->target, 3, nullptr, nullptr, nullptr, nullptr);
    fn_71001d44bc(self->target, self->field_0xd0);
    fn_71001cde84(self->target, 1, true, true);
    fn_71001cde48(self->target);
    fn_71001cdd18(self->target);
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
    fn_71001d0ae4(self->target);
    fn_71001cdd70(self->target);
}
