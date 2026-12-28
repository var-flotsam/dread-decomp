// GUI::CSpriteGrid unit: lays out the sprite's nine-slice grid. Each of the 3x3 cells shows a third of the
// source rectangle; the corner columns and rows take the scaled size of a third of the texture, the middle
// ones what is left of the object's size, and the sprite is centred on the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkGuiAnchor.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkTU1722.h"
#include "types.h"

using base::math::CVector3D;

UnkGuiPos fn_71011f6344(const UnkGuiAnchor* self);
f32 fn_710020b148(char* p0, char* p1);
char* fn_7100195e5c(char* p0, u32 p1, f32 f0);                       // a column's width
char* fn_7100195e88(char* p0, u32 p1, f32 f0);                       // a row's height
char* fn_7100195eb4(char* p0, u32 p1, u32 p2, char* p3, char* p4);  // a cell's position and size in the source

// The original loads a third argument (zero) that the two-parameter declaration lacks.
using UnkFramePixelsFn = UnkLabelVec2 (*)(s32 key, const UnkLabelVec2* v, bool flag);

static inline UnkLabelVec2 operator+(const UnkLabelVec2& a, const UnkLabelVec2& b) {
    return UnkLabelVec2(a.x + b.x, a.y + b.y);
}
static inline UnkLabelVec2 operator-(const UnkLabelVec2& a, const UnkLabelVec2& b) {
    return UnkLabelVec2(a.x - b.x, a.y - b.y);
}
static inline UnkLabelVec2 operator*(const UnkLabelVec2& v, f32 factor) {
    return UnkLabelVec2(v.x * factor, v.y * factor);
}

static inline UnkLabelVec2 Scaled(UnkLabelVec2 v, f32 across, f32 down) {
    v.x *= across;
    v.y *= down;
    return v;
}

struct UnkSpriteMesh_l1fd39c {
    u8 pad_0x0[0x78];
    char* grid;
};

// The sprite the grid draws: its transform at +0x18, its mesh at +0x128 and a flag that it must be rebuilt.
struct UnkGridSprite_l1fd39c {
    u8 pad_0x0[0x18];
    char transform[0xf8];
    u8 pad_0x110[0x3];
    bool dirty;
    u8 pad_0x114[0x14];
    UnkSpriteMesh_l1fd39c* mesh;

    void SetPosition(const UnkLabelVec2& place, f32 depth) {
        CVector3D pos = {place.x, place.y, depth};
        fn_710020b148(transform, reinterpret_cast<char*>(&pos));
    }
    void SetCell(u32 col, u32 row, UnkLabelVec2& pos, UnkLabelVec2& size) {
        fn_7100195eb4(mesh->grid, col, row, reinterpret_cast<char*>(&pos), reinterpret_cast<char*>(&size));
        dirty = true;
    }
    void SetColumnWidth(u32 col, f32 width) {
        fn_7100195e5c(mesh->grid, col, width);
        dirty = true;
    }
    void SetRowHeight(u32 row, f32 height) {
        fn_7100195e88(mesh->grid, row, height);
        dirty = true;
    }
};
static_assert(__builtin_offsetof(UnkGridSprite_l1fd39c, mesh) == 0x128, "sprite layout");

// The texture's source rectangle.
struct UnkGridSource_l1fd39c {
    u8 pad_0x0[0x8];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
};

// The object's derived state as the grid reads it: its anchor, its size, its scale, its depth and its frame.
struct UnkGridState_l1fd39c {
    UnkGuiAnchor anchor;
    u8 pad_0x10[0x4];
    f32 width;
    f32 height;
    f32 scale_x;
    f32 scale_y;
    f32 depth;
    u8 pad_0x28[0x10];
    s32 stage_key;
};
static_assert(__builtin_offsetof(UnkGridState_l1fd39c, stage_key) == 0x38, "state layout");

struct UnkSpriteGrid;

struct UnkSpriteGridView_l1fd39c {
    u8 pad_0x0[0x190];
    UnkGridSprite_l1fd39c* sprite;
    u8 pad_0x198[0x8];
    UnkGridSource_l1fd39c* source;
    u8 pad_0x1a8[0x3a];
    bool laid_out;
};
static_assert(__builtin_offsetof(UnkSpriteGridView_l1fd39c, laid_out) == 0x1e2, "grid layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71011fd39c(UnkSpriteGrid* grid) {
    UnkSpriteGridView_l1fd39c* self = reinterpret_cast<UnkSpriteGridView_l1fd39c*>(grid);
    UnkGridState_l1fd39c* state =
        reinterpret_cast<UnkGridState_l1fd39c*>(fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(grid)));
    if (self->sprite != nullptr) {
        const UnkGridSource_l1fd39c* source = self->source;
        f32 x = source->x;
        f32 y = source->y;
        f32 source_w = source->width;
        f32 source_h = source->height;
        UnkLabelVec2 texture =
            fn_7100b82b18(reinterpret_cast<const UnkLabelSource*>(source), state->stage_key);
        UnkLabelVec2 cell(source_w * (1.0f / 3.0f), source_h * (1.0f / 3.0f));

        UnkLabelVec2 size(state->width * state->scale_x, state->height * state->scale_y);
        UnkLabelVec2 margin((state->scale_x - 1.0f) * 6.0f, (state->scale_y - 1.0f) * 6.0f);
        UnkLabelVec2 border = fn_71011b8078(state->stage_key, margin);
        UnkLabelVec2 inner(size.x - (border.x + border.x), size.y - (border.y + border.y));
        UnkLabelVec2 origin = fn_71011f6344(&state->anchor);
        UnkLabelVec2 center = (size - inner) * 0.5f + origin;
        UnkLabelVec2 placed =
            reinterpret_cast<UnkFramePixelsFn>(fn_71011b7ec0)(state->stage_key, &center, false);
        self->sprite->SetPosition(placed, state->depth);

        UnkLabelVec2 corner(texture.x * (1.0f / 3.0f), texture.y * (1.0f / 3.0f));
        for (u32 row = 0; row < 3; ++row) {
            for (u32 col = 0; col < 3; ++col) {
                UnkLabelVec2 pos = UnkLabelVec2(x, y) + Scaled(cell, col, row);
                self->sprite->SetCell(col, row, pos, cell);
                if (col != 1 && row != 1) {
                    if (col == 0)
                        inner.y -= corner.y;
                    if (row == 0)
                        inner.x -= corner.x;
                    UnkLabelVec2 edge = fn_71011b7f48(state->stage_key, corner);
                    edge.x += edge.x;
                    edge.y += edge.y;
                    self->sprite->SetColumnWidth(col, edge.x);
                    self->sprite->SetRowHeight(row, edge.y);
                }
            }
        }

        UnkLabelVec2 middle = fn_71011b7f48(state->stage_key, inner);
        middle.x += middle.x;
        middle.y += middle.y;
        self->sprite->SetColumnWidth(1, middle.x);
        self->sprite->SetRowHeight(1, middle.y);
    }
    self->laid_out = true;
}
