#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkGuiFrames.h"
#include "types.h"

struct UnkSpriteRenderer {
    u8 pad_0x0[0x48];
    f32 width;                    // 0x48
    f32 height;                   // 0x4c
    UnkLabelVec2 origin;          // 0x50: the texture rectangle's corner
    UnkLabelVec2 extent;          // 0x58: and its size
    base::math::CVector4D color;  // 0x60
    u8 pad_0x70[0x136 - 0x70];
    bool field_0x136;
};
static_assert(__builtin_offsetof(UnkSpriteRenderer, field_0x136) == 0x136, "layout");

struct UnkSpriteModel {
    u8 pad_0x0[0x78];
    UnkSpriteRenderer* renderer;  // 0x78
};

struct UnkSpriteNode {
    u8 pad_0x0[0x18];
    UnkToggle field_0x18;
    UnkSpriteModel* model;  // 0x128
};
static_assert(__builtin_offsetof(UnkSpriteNode, model) == 0x128, "layout");
