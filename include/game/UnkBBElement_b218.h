#pragma once

// One 0x190-byte element of a billboard node (unit 2560's lists of elements; their code is unit 1159's,
// tools/tu_map.py). The destructor (fn_7100744d48) and the per-frame update (fn_7100744e4c) are out of line.
// Only the members the update reads are named.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "types.h"

struct UnkBBElementRender_b218 {
    f32 pos[3];
    base::color::CColor4F color;  // 0xc
    u8 pad_0x1c[4];
    u8 field_0x20;
    u8 field_0x21;
    u8 field_0x22;
    u8 field_0x23;
    u8 layer;  // 0x24
};

struct UnkBBElementParent_b218 {
    u8 pad_0x0[0x24];
    u8 visible;  // 0x24
    u8 pad_0x25[0x17];
    u8 layer;  // 0x3c
};

struct UnkBBElementName_b218 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkBBElementNamed_b218 {
    UnkBBElementName_b218* name;
};

struct UnkBBElement_b218 {
    u8 pad_0x0[0x10];
    UnkBBElementParent_b218* parent;  // 0x10
    UnkBBElementRender_b218* render;  // 0x18
    u8 pad_0x20[4];
    u8 visible;  // 0x24
    u8 enabled;  // 0x25
    u8 pad_0x26[0x26];
    u8 layer_offset;  // 0x4c
    u8 pad_0x4d[0xb];
    UnkBBElementNamed_b218* named;  // 0x58
    u8 pad_0x60[0x5c];
    u8 layer;  // 0xbc
    u8 pad_0xbd[3];
    f32 alpha;  // 0xc0
    u8 pad_0xc4[0x54];
    base::color::CColor4F color;         // 0x118
    f32 blend_time;                      // 0x128
    f32 blend_remaining;                 // 0x12c
    base::color::CColor4F target_color;  // 0x130
    base::color::CColor4F start_color;   // 0x140
    u8 hide_after_blend;                 // 0x150
    u8 pad_0x151[0x3f];

    ~UnkBBElement_b218() asm("fn_7100744d48");
};
static_assert(__builtin_offsetof(UnkBBElement_b218, named) == 0x58, "layout");
static_assert(__builtin_offsetof(UnkBBElement_b218, layer) == 0xbc, "layout");
static_assert(__builtin_offsetof(UnkBBElement_b218, color) == 0x118, "layout");
static_assert(__builtin_offsetof(UnkBBElement_b218, hide_after_blend) == 0x150, "layout");
static_assert(sizeof(UnkBBElement_b218) == 0x190, "layout");

void fn_7100744e4c(UnkBBElement_b218* element, f32 dt);  // the per-frame update
