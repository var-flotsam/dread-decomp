// GUI::CSpriteGrid (unit 2757): pushes the grid's cell size, tint, texture rectangle (mirrored when asked)
// and column and row counts to its sprite node's renderer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector4D;

struct UnkQuadGrid_l195854;
struct UnkSpriteGrid;
struct UnkSpriteGrid_l1fcd00;
struct UnkSpriteImage_l1fd9c8;

struct UnkSpriteRenderer_l1fd9c8 {
    u8 pad_0x0[0x48];
    f32 width;            // 0x48
    f32 height;           // 0x4c
    UnkLabelVec2 origin;  // 0x50: the texture rectangle's corner
    UnkLabelVec2 extent;  // 0x58: and its size
    CVector4D color;      // 0x60

    void SetColor(const CColor4F& value) {
        const CVector4D& channels = fn_7100030878(&value);
        fn_710007b518(&color, &channels);
    }
};

struct UnkSpriteModel_l1fd9c8 {
    u8 pad_0x0[0x78];
    UnkSpriteRenderer_l1fd9c8* renderer;  // 0x78
};

void fn_71011fd8d4(UnkSpriteGrid_l1fcd00* self);
void fn_7100b7eb68(UnkSpriteImage_l1fd9c8* image, UnkLabelVec2* origin, UnkLabelVec2* extent);
void fn_7100195854(UnkQuadGrid_l195854* self, u32 cols, u32 rows);
void fn_71001c39c8(void* self, s32 mode);
void fn_71011fd39c(UnkSpriteGrid* self);

static inline void SetPoint(UnkLabelVec2& point, const UnkLabelVec2& value) {
    point.x = value.x;
    point.y = value.y;
}

struct UnkSpriteNode_l1fd9c8 {
    u8 pad_0x0[0x113];
    bool dirty;  // 0x113
    u8 pad_0x114[0x14];
    UnkSpriteModel_l1fd9c8* model;  // 0x128

    void SetWidth(f32 width) {
        model->renderer->width = width;
        dirty = true;
    }
    void SetHeight(f32 height) {
        model->renderer->height = height;
        dirty = true;
    }
    void SetColor(const CColor4F& color) {
        model->renderer->SetColor(color);
        dirty = true;
    }
    void SetExtent(const UnkLabelVec2& extent) {
        SetPoint(model->renderer->extent, extent);
        dirty = true;
    }
    void SetOrigin(const UnkLabelVec2& origin) {
        SetPoint(model->renderer->origin, origin);
        dirty = true;
    }
    void SetGrid(u32 cols, u32 rows) {
        fn_7100195854(reinterpret_cast<UnkQuadGrid_l195854*>(model->renderer), cols, rows);
        dirty = true;
    }
    void SetMode(s32 mode) { fn_71001c39c8(model, mode); }
};

struct UnkSpriteImageRef_l1fd9c8 {
    u8 pad_0x0[0x18];
    UnkSpriteImage_l1fd9c8* image;  // 0x18
};

struct UnkSpriteGrid_l1fd9c8 {
    u8 pad_0x0[0x190];
    UnkSpriteNode_l1fd9c8* node;  // 0x190
    u8 pad_0x198[0x8];
    UnkSpriteImageRef_l1fd9c8* image;  // 0x1a0
    u8 pad_0x1a8[0x8];
    CColor4F color;       // 0x1b0
    UnkLabelVec2 origin;  // 0x1c0
    UnkLabelVec2 extent;  // 0x1c8
    u8 pad_0x1d0[0x4];
    u32 cols;     // 0x1d4
    u32 rows;     // 0x1d8
    s32 mode;     // 0x1dc
    bool flip_x;  // 0x1e0
    bool flip_y;  // 0x1e1
};
static_assert(__builtin_offsetof(UnkSpriteGrid_l1fd9c8, flip_y) == 0x1e1, "UnkSpriteGrid_l1fd9c8 layout");

extern const f32 g_unk_710164d1c8;

// A colour scaled by the global tint, no channel below zero.
static inline CColor4F Tinted(const CColor4F& in) {
    f32 r = in.r * g_unk_710164d1c8;
    f32 g = in.g * g_unk_710164d1c8;
    f32 b = in.b * g_unk_710164d1c8;
    f32 a = in.a * g_unk_710164d1c8;
    CColor4F color;
    color.r = r <= 0.0f ? 0.0f : r;
    color.g = g <= 0.0f ? 0.0f : g;
    color.b = b <= 0.0f ? 0.0f : b;
    color.a = a <= 0.0f ? 0.0f : a;
    return color;
}

void fn_71011fd9c8(UnkSpriteGrid_l1fcd00* grid) {
    auto* self = reinterpret_cast<UnkSpriteGrid_l1fd9c8*>(grid);
    fn_71011fd8d4(grid);
    if (!self->node || self->cols == 0 || self->rows == 0)
        return;

    // The size of a cell, in the frame's units and then in the renderer's.
    UnkGuiObjectState* state = fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self));
    const f32 width = state->field_0x14.x * state->field_0x1c.x;
    const f32 height = state->field_0x14.y * state->field_0x1c.y;
    const f32 cols = self->cols;
    const f32 rows = self->rows;
    UnkLabelVec2 cell(width / cols, height / rows);
    SetPoint(cell, fn_71011b8160(state->stage_key, cell));
    UnkLabelVec2 size = fn_71011b7f48(state->stage_key, cell);
    size.x *= 2.0f;
    size.y *= 2.0f;
    self->node->SetWidth(size.x);
    self->node->SetHeight(size.y);
    self->node->SetColor(Tinted(self->color));

    UnkLabelVec2 origin = self->origin;
    UnkLabelVec2 extent = self->extent;
    if (self->flip_x) {
        origin.x = origin.x + extent.x;
        extent.x = -extent.x;
    }
    if (self->flip_y) {
        origin.y = origin.y + extent.y;
        extent.y = -extent.y;
    }
    if (self->image)
        fn_7100b7eb68(self->image->image, &origin, &extent);
    self->node->SetExtent(extent);
    self->node->SetOrigin(origin);
    self->node->SetGrid(self->cols, self->rows);
    self->node->SetMode(self->mode);
    if (self->cols == 3 && self->rows == 3)
        fn_71011fd39c(reinterpret_cast<UnkSpriteGrid*>(self));
}
