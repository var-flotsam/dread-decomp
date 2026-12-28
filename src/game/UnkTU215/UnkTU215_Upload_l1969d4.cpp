// Unit 215: refreshes the vertex data (corners, rectangles, colors) of the dirty quads and uploads
// the three streams into the next of two buffers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/Matrix44.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU178.h"
#include "game/UnkTU182.h"
#include "game/UnkTU54.h"

extern base::math::Vector3 g_unk_7101a1e048;
extern base::math::Vector3 g_unk_7101a1e054;
extern base::math::Vector3 g_unk_7101a1e060;
extern base::math::Vector3 g_unk_7101a1e06c;

struct UnkQuadPoint {
    f32 x;
    f32 y;
};

struct UnkQuadColor {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
};

struct UnkQuadPoints_l1969d4 {
    UnkQuadPoint points[4];
};

struct UnkQuadColors {
    UnkQuadColor colors[4];
};

struct UnkQuadItem {
    base::math::Matrix44 transform;
    u8 pad_0x40[0x1c];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    UnkQuadColor color;
    u8 pad_0x7c[0x4];
    u8 transformDirty;
    u8 rectDirty;
    u8 colorDirty;
};
static_assert(__builtin_offsetof(UnkQuadItem, x) == 0x5c);
static_assert(__builtin_offsetof(UnkQuadItem, color) == 0x6c);
static_assert(__builtin_offsetof(UnkQuadItem, transformDirty) == 0x80);

struct UnkQuadBatch {
    u8 pad_0x0[0x20];
    UnkGfxBuffer252* buffers[2];
    u8 pad_0x30[0x68];
    u32 current;
    u8 pad_0x9c[0x64];
    UnkQuadPoints_l1969d4* corners;
    UnkQuadPoints_l1969d4* rects;
    UnkQuadColors* colors;
    u32 capacity;
    u8 pad_0x11c[0xc];
    UnkQuadItem** items;
    u32 count;
    u8 pad_0x134;
    u8 dirty;
    u8 pad_0x136;
    u8 refreshAll;
};
static_assert(__builtin_offsetof(UnkQuadBatch, current) == 0x98);
static_assert(__builtin_offsetof(UnkQuadBatch, corners) == 0x100);
static_assert(__builtin_offsetof(UnkQuadBatch, items) == 0x128);
static_assert(__builtin_offsetof(UnkQuadBatch, refreshAll) == 0x137);

static inline void SetColor(UnkQuadColor* dst, const UnkQuadColor& src) {
    dst->r = src.r;
    dst->g = src.g;
    dst->b = src.b;
    dst->a = src.a;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001969d4(UnkQuadBatch* self) {
    if (!self->dirty)
        return;
    self->dirty = 0;

    UnkQuadColors* colors = self->colors;
    UnkQuadPoints_l1969d4* rectData = self->rects;
    UnkQuadPoints_l1969d4* cornerData = self->corners;
    for (u64 i = 0; i < self->count; i++) {
        UnkQuadItem* item = self->items[i];

        if (item->transformDirty || self->refreshAll) {
            item->transformDirty = 0;
            base::math::Matrix44 m;
            base::math::CopyMatrix(&m, fn_710002614c(&item->transform));
            fn_710015bf40(&m, 1.0f);
            const UnkMat4f* mat = reinterpret_cast<const UnkMat4f*>(&m);
            base::math::Vector3 p0 = TransformPointByMatrixWithPerspectiveDivide(mat, &g_unk_7101a1e048);
            base::math::Vector3 p1 = TransformPointByMatrixWithPerspectiveDivide(mat, &g_unk_7101a1e054);
            base::math::Vector3 p2 = TransformPointByMatrixWithPerspectiveDivide(mat, &g_unk_7101a1e060);
            base::math::Vector3 p3 = TransformPointByMatrixWithPerspectiveDivide(mat, &g_unk_7101a1e06c);
            UnkQuadPoints_l1969d4& corners = cornerData[i];
            corners.points[0].x = p0.x;
            corners.points[0].y = p0.y;
            corners.points[1].x = p1.x;
            corners.points[1].y = p1.y;
            corners.points[2].x = p2.x;
            corners.points[2].y = p2.y;
            corners.points[3].x = p3.x;
            corners.points[3].y = p3.y;
        }

        if (item->rectDirty || self->refreshAll) {
            item->rectDirty = 0;
            UnkQuadPoints_l1969d4& rect = rectData[i];
            rect.points[0].x = item->x;
            rect.points[0].y = item->y + item->height;
            rect.points[1].x = item->x;
            rect.points[1].y = item->y;
            rect.points[2].x = item->x + item->width;
            rect.points[2].y = item->y;
            rect.points[3].x = item->x + item->width;
            rect.points[3].y = item->y + item->height;
        }

        if (item->colorDirty || self->refreshAll) {
            item->colorDirty = 0;
            SetColor(&colors[i].colors[0], item->color);
            SetColor(&colors[i].colors[1], item->color);
            SetColor(&colors[i].colors[2], item->color);
            SetColor(&colors[i].colors[3], item->color);
        }
    }

    u32 next = 1 - self->current;
    u32 capacity = self->capacity;
    self->refreshAll = 0;
    self->current = next;
    fn_7100161d70(self->buffers[next]);
    fn_7100161e60(self->buffers[next], 0, 0, 0, fn_71001622f0(2, 3), self->corners, self->count * 32, 0);
    fn_7100161e60(self->buffers[next], 2, 0, capacity * 32, fn_71001622f0(2, 3), self->rects, self->count * 32, 0);
    fn_7100161e60(self->buffers[next], 5, 0, capacity * 64, fn_71001622f0(4, 3), self->colors, self->count * 64, 0);
    fn_7100161dc0(self->buffers[next]);
}
