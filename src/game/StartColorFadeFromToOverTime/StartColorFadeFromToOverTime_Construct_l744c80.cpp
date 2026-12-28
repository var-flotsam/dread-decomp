// Unit 1159: constructor of a colour-fading element, setting every field to its default and binding the
// callback at +0xc8 to the element itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/Vector3.h"
#include "game/UnkTU1160.h"
#include "types.h"

using base::color::CColor4F;
using base::math::Vector3;

extern char g_unk_7101a6d9f0[];
void fn_7100745714();

struct UnkFadeElement_l744c80 {
    const void* vtable;
    void* field_0x8;
    void* field_0x10;
    void* owner;     // 0x18
    s32 field_0x20;
    bool field_0x24;
    bool field_0x25;
    u32 field_0x28;
    Vector3 field_0x2c;
    Vector3 field_0x38;
    u8 pad_0x44[8];
    bool field_0x4c;
    u64 field_0x50;
    u64 field_0x58;
    u32 field_0x60;
    CColor4F field_0x64;
    u8 pad_0x74[4];
    u8 sub_0x78[0x50];
    UnkFadeElement_l744c80* callback_context;  // 0xc8
    void (*callback)();                        // 0xd0
    Vector3 field_0xd8;
    u8 pad_0xe4[4];
    CColor4F field_0xe8;
    CColor4F field_0xf8;
    CColor4F field_0x108;
    CColor4F field_0x118;
    f32 time_left;  // 0x128
    f32 time;       // 0x12c
    CColor4F fade_to;    // 0x130
    CColor4F fade_from;  // 0x140
    bool field_0x150;
    u64 field_0x158;
    u64 field_0x160;
    u64 field_0x168;
    bool field_0x170;
    bool field_0x171;
    Vector3 field_0x174;
    bool field_0x180;
    bool field_0x181;
    f32 field_0x184;
    bool field_0x188;
};
static_assert(__builtin_offsetof(UnkFadeElement_l744c80, sub_0x78) == 0x78, "layout");
static_assert(__builtin_offsetof(UnkFadeElement_l744c80, time_left) == 0x128, "layout");
static_assert(__builtin_offsetof(UnkFadeElement_l744c80, field_0x174) == 0x174, "layout");
static_assert(__builtin_offsetof(UnkFadeElement_l744c80, field_0x188) == 0x188, "layout");

static inline void SetZero(Vector3& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}

void fn_7100744c80(UnkFadeElement_l744c80* self) {
    self->vtable = g_unk_7101a6d9f0 + 0x10;
    self->field_0x8 = nullptr;
    self->field_0x10 = nullptr;
    self->owner = nullptr;
    self->field_0x20 = -1;
    self->field_0x24 = false;
    self->field_0x25 = true;
    SetZero(self->field_0x2c);
    SetZero(self->field_0x38);
    self->field_0x4c = false;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    self->field_0x64.Set(1.0f, 1.0f, 1.0f, 1.0f);
    fn_71007457cc(self->sub_0x78);
    SetZero(self->field_0xd8);
    self->field_0xe8.Set(0.0f, 0.0f, 0.0f, 0.0f);
    self->field_0xf8.Set(0.0f, 0.0f, 0.0f, 0.0f);
    self->field_0x108.Set(1.0f, 1.0f, 1.0f, 1.0f);
    self->field_0x118.Set(1.0f, 1.0f, 1.0f, 1.0f);
    self->time_left = 0.0f;
    self->time = 0.0f;
    self->fade_to.Set(0.0f, 0.0f, 0.0f, 0.0f);
    self->fade_from.Set(0.0f, 0.0f, 0.0f, 0.0f);
    self->field_0x150 = false;
    self->field_0x158 = 0;
    self->field_0x160 = 0;
    self->field_0x168 = 0;
    self->field_0x170 = false;
    self->field_0x171 = false;
    SetZero(self->field_0x174);
    self->field_0x180 = false;
    self->field_0x181 = false;
    self->field_0x184 = 1.0f;
    self->field_0x188 = true;
    self->callback_context = self;
    self->callback = fn_7100745714;
}
