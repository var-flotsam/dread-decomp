// Unit 260: renders the owner's combine pass: binds its eight textures, sets the scene parameters and clears
// to the owner's own colour or the given one. Names and layouts are placeholders.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkTU259.h"
#include "base/UnkPooledStrId.h"
#include "game/UnkRenderTargetA1.h"

using base::global::CStrId;
using base::math::CVector4D;

extern CStrId g_unk_716e596158 __attribute__((visibility("hidden")));

void fn_71001d09a8(UnkRenderTargetA1* target, const CVector4D& v);
void fn_71001d09b8(UnkRenderTargetA1* target, f32 a, f32 b);
void fn_71001d09d0(UnkRenderTargetA1* target, f32 a);

// An 8-byte entry aligned to 4 (the list holds them from +0x4).
struct UnkBindEntry_l1da650 {
    u32 field_0x0;  // 0x0
    u32 field_0x4;  // 0x4
};

struct UnkBindList_l1da650 {
    u32 field_0x0;  // 0x0, the number of entries
    UnkBindEntry_l1da650 field_0x4[16];  // 0x4
    u64 field_0x88;  // 0x88

    UnkBindList_l1da650() : field_0x0(0) {}

    void Add(const UnkBindEntry_l1da650& entry) {
        field_0x4[field_0x0] = entry;
        ++field_0x0;
    }
};

struct UnkRenderOwner_l1da650 {
    u8 pad_0x0[0xf0];
    UnkRenderTargetA1* target;  // 0xf0
    u8 pad_0xf8[0x8];
    u64 field_0x100;  // 0x100
    u8 pad_0x108[0x28];
    f32 field_0x130[3];  // 0x130
    u8 pad_0x13c[0x14];
    f32 field_0x150;  // 0x150
    f32 field_0x154;  // 0x154
    f32 field_0x158;  // 0x158
    u8 pad_0x15c[0x104];
    UnkBindEntry_l1da650 field_0x260;  // 0x260
    UnkBindEntry_l1da650 field_0x268;  // 0x268
    UnkBindEntry_l1da650 field_0x270;  // 0x270
    u8 pad_0x278[0x1e8];
    UnkBindEntry_l1da650 field_0x460;  // 0x460
    u8 pad_0x468[0x8];
    UnkBindEntry_l1da650 field_0x470[3];  // 0x470
    u8 pad_0x488[0x10];
    UnkBindEntry_l1da650 field_0x498;  // 0x498
    u8 pad_0x4a0[0xa9b1];
    u8 field_0xae51;  // 0xae51
};

void fn_71001da650(UnkRenderOwner_l1da650* self, void*, void*, const f32* values) {
    fn_71001cdd6c(self->target, g_unk_716e596158);

    UnkBindList_l1da650 list;
    list.Add(self->field_0x260);
    list.Add(self->field_0x268);
    list.Add(self->field_0x270);
    list.Add(self->field_0x498);
    list.Add(self->field_0x460);
    list.Add(self->field_0x470[0]);
    list.Add(self->field_0x470[1]);
    list.Add(self->field_0x470[2]);
    list.field_0x88 = 0;
    fn_71001cdba4(self->target, &list);
    fn_71001cdd74(self->target, &self->field_0x100);

    // The owner's own colour when its flag is set, the caller's otherwise.
    base::math::Vector3 colour;
    if (!self->field_0xae51) {
        colour.x = values[0];
        colour.y = values[1];
        colour.z = values[2];
    } else {
        colour.x = self->field_0x130[0];
        colour.y = self->field_0x130[1];
        colour.z = self->field_0x130[2];
    }

    fn_71001d09a8(reinterpret_cast<UnkRenderTargetA1*>(self->target), *reinterpret_cast<const CVector4D*>(self->field_0x130));
    fn_71001d09b8(self->target, self->field_0x150, self->field_0x154);
    fn_71001ced08(self->target, self->field_0xae51);
    fn_71001d09d0(self->target, self->field_0x158);
    fn_71001cc550(self->target, 1, 0, 0);
    fn_71001d1e78(self->target, colour.x, colour.y, colour.z, 0.0f);
    fn_71001cc570(self->target);
    fn_71001cde48(self->target);
    fn_71001cdd18(self->target);
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
    fn_71001cdd70(self->target);
}
