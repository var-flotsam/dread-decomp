#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/WideString.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkBlendLayer224.h"
#include "game/UnkSphere.h"
#include "types.h"

struct UnkFrameSource;

void fn_710019dbf4(UnkBlendLayer224* self);
void fn_710019db74(UnkBlendLayer224* self, f32 r, f32 g, f32 b, f32 a);

struct UnkTextNode257 {
    u64 field_0x0;
    u32 field_0x8;
    u8 pad_0xc[0x4];
    void* field_0x10;
    u32 field_0x18;
    u8 pad_0x1c[0x4];
    UnkSphere field_0x20;
    u8 field_0x70;
    u8 pad_0x71[0x7];
    UnkBlendLayer224* layer;      // 0x78
    UnkFrameSource* font;         // 0x80
    base::math::Vector3 position;  // 0x88
    base::math::CVector2D scale;  // 0x94
    f32 field_0x9c[4];
    u8 pad_0xac[0x4];
    base::WideString text;  // 0xb0
    f32 field_0xd0;
    f32 field_0xd4;
    s32 mode;           // 0xd8
    u32 visible_count;  // 0xdc
    bool field_0xe0;
    bool font_changed;  // 0xe1
    bool text_changed;  // 0xe2
    bool field_0xe3;
    u32 field_0xe4;

    void SetAdditive(bool additive) {
        UnkBlendLayer224* l = layer;
        l->additive = additive;
        fn_710019dbf4(l);
    }
    void SetColour(f32 r, f32 g, f32 b, f32 a) { fn_710019db74(layer, r, g, b, a); }
};
static_assert(__builtin_offsetof(UnkTextNode257, layer) == 0x78, "UnkTextNode257 layout");
static_assert(__builtin_offsetof(UnkTextNode257, text) == 0xb0, "UnkTextNode257 layout");
static_assert(__builtin_offsetof(UnkTextNode257, visible_count) == 0xdc, "UnkTextNode257 layout");
static_assert(__builtin_offsetof(UnkTextNode257, field_0xe4) == 0xe4, "UnkTextNode257 layout");
