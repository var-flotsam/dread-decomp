// Unit 243: fills one slot's vertex arrays from a billboard's visible quads (flat quads, quads turned to the camera by
// the material, or a box of ten faces for each), hands them to the slot's vertex buffer and makes the drawable use
// that slot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU182.h"
#include "game/UnkTU221.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkV4_b47.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector4D;
using base::math::UnkVector4D;
using base::math::Vector3;

struct UnkColor4f_076920 {
    f32 r, g, b, a;
    UnkColor4f_076920(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
    UnkColor4f_076920(const UnkColor4f_076920& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
};

struct UnkSlotOwner_b260;
struct UnkSlotOwner_l1b7158;
struct UnkObj_71001541a0;

UnkV4_b47 fn_71000307d0(const UnkV4_b47* a, const UnkV4_b47* b);
UnkColor4f_076920 fn_7100076920(u32 packed);
void fn_71001b5018(UnkSlotOwner_b260* self, u32 index);
void fn_71001b7158(UnkSlotOwner_l1b7158* self, u32 index);

// One quad: its corners lie around `position`, and a negative scale mirrors the texture's cell.
struct UnkQuad_l1b5348 {
    Vector3 position;
    UnkV4_b47 color;    // 0xc
    u32 packed_tint;    // 0x1c
    u8 cell_column;     // 0x20
    u8 cell_row;        // 0x21
    s8 width_scale;     // 0x22
    s8 height_scale;    // 0x23
    u8 turn;            // 0x24: 255 is a full turn
    u8 pad_0x25[3];
};
static_assert(sizeof(UnkQuad_l1b5348) == 0x28, "UnkQuad_l1b5348 layout");

// The arrays of one slot, one element per corner.
struct UnkCornerArrays_l1b5348 {
    Vector3* positions;
    Vector3* centers;     // modes 2 and 3 only
    Vector3* normals;     // 0x10
    Vector3* tangents;
    CVector2D* uvs;       // 0x20
    CVector4D* colors;
    CVector4D* tints;     // 0x30: mode 3 only
};

struct UnkSlot_l1b5348 {
    UnkGfxBuffer252* vertices;
    UnkObj_71001541a0* indices;
    UnkCornerArrays_l1b5348 arrays;  // 0x10
    u32 corner_count;                // 0x48
    bool active;
    u8 pad_0x4d[3];
};
static_assert(sizeof(UnkSlot_l1b5348) == 0x50, "UnkSlot_l1b5348 layout");

struct UnkDrawRange_l1b5348 {
    u8 pad_0x0[0xc];
    u32 index_count;  // 0xc
};

struct UnkDrawable_l1b5348 {
    UnkObj_71001541a0* indices;
    UnkGfxBuffer252* vertices;
    u8 pad_0x10[8];
    UnkDrawRange_l1b5348* range;  // 0x18
    u8 pad_0x20[0x114 - 0x20];
    Vector3 sort_center;  // 0x114
    f32 sort_radius;        // 0x120
    u32 flags;              // 0x124: bit 0, sorted by the centre above; bit 1, the corners are given by their centre
};
static_assert(sizeof(UnkDrawable_l1b5348) == 0x128, "UnkDrawable_l1b5348 layout");

struct UnkQuadDrawer_l1b5348 {
    u8 pad_0x0[0x80];
    UnkDrawable_l1b5348 drawable;  // 0x80
    u8 pad_0x1a8[0x1cc - 0x1a8];
    bool shown;  // 0x1cc
    u8 pad_0x1cd[3];
    UnkQuad_l1b5348* quads;  // 0x1d0
    u32 count;               // 0x1d8
    u32 capacity;            // 0x1dc
    UnkSlot_l1b5348 slots[2];  // 0x1e0
    u32 current;               // 0x280: the slot drawn now
    f32 cell_width;            // 0x284
    f32 cell_height;           // 0x288
    f32 size;                  // 0x28c
    u8 pad_0x290[0x2f4 - 0x290];
    u32 mode;  // 0x2f4
    u8 pad_0x2f8[4];
    UnkV4_b47 tint;  // 0x2fc
    u8 pad_0x30c[0x33c - 0x30c];
    Vector3 axis;   // 0x33c: what a quad turns about
    Vector3 up;     // 0x348
    Vector3 right;  // 0x354
    Vector3 sort_center;  // 0x360
    f32 sort_radius;        // 0x36c
    u8 pad_0x370[2];
    bool turned;          // 0x372
    u8 pad_0x373;
    bool has_sort_center;  // 0x374
    bool fades_near;       // 0x375
};
static_assert(__builtin_offsetof(UnkQuadDrawer_l1b5348, slots) == 0x1e0, "UnkQuadDrawer_l1b5348 layout");
static_assert(__builtin_offsetof(UnkQuadDrawer_l1b5348, mode) == 0x2f4, "UnkQuadDrawer_l1b5348 layout");
static_assert(__builtin_offsetof(UnkQuadDrawer_l1b5348, fades_near) == 0x375, "UnkQuadDrawer_l1b5348 layout");

static inline f32 NonNegative(f32 v) {
    return v <= 0.0f ? 0.0f : v;
}

static inline UnkV4_b47 NonNegativeColor(const UnkV4_b47& color) {
    UnkV4_b47 r;
    r.x = NonNegative(color.x);
    r.y = NonNegative(color.y);
    r.z = NonNegative(color.z);
    r.w = NonNegative(color.w);
    return r;
}

static inline UnkV4_b47 MultiplyColors(const UnkV4_b47& a, const UnkV4_b47& b) {
    return fn_71000307d0(&a, &b);
}

static inline f32 LerpClamped(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return to * t + from * (1.0f - t);
}

// Scales a colour's red, green and blue, and leaves its alpha.
static inline void ScaleColor(UnkV4_b47& color, f32 scale) {
    color.x = NonNegative(scale * color.x);
    color.y = NonNegative(scale * color.y);
    color.z = NonNegative(scale * color.z);
    color.w = NonNegative(color.w);
}

static inline CVector4D ToVector(const UnkV4_b47& color) {
    return CVector4D{color.x, color.y, color.z, color.w};
}

static inline Vector3 Scaled(f32 scale, const Vector3& v) {
    return Vector3(scale * v.x, scale * v.y, scale * v.z);
}

// Where the next four corners go: a box writes one face at a time.
struct UnkFace_l1b5348 {
    u32 first;
    Vector3* normals[4];
    CVector4D* colors[4];

    UnkFace_l1b5348(const UnkCornerArrays_l1b5348& arrays, u32& vertex)
        : first(vertex),
          normals{&arrays.normals[vertex], &arrays.normals[vertex + 1], &arrays.normals[vertex + 2],
                  &arrays.normals[vertex + 3]},
          colors{&arrays.colors[vertex], &arrays.colors[vertex + 1], &arrays.colors[vertex + 2],
                 &arrays.colors[vertex + 3]} {
        vertex += 4;
    }
};

// Writes one corner of a face; the positions are stored in another order than the rest.
static inline void WriteCorner(const UnkCornerArrays_l1b5348& arrays, const UnkFace_l1b5348& face, u32 place,
                               u32 corner, const Vector3& position, const Vector3& normal, const CVector4D& color,
                               f32 u, f32 v) {
    arrays.positions[face.first + place] = position;
    *face.normals[corner] = normal;
    fn_710007b518(face.colors[corner], &color);
    arrays.uvs[face.first + corner].x = u;
    arrays.uvs[face.first + corner].y = v;
}

static inline void Hide(UnkQuadDrawer_l1b5348* self, UnkDrawable_l1b5348* drawable) {
    self->shown = false;
    self->drawable.vertices = nullptr;
    fn_710019ab0c(reinterpret_cast<UnkStruct_710019ab0c*>(drawable));
    self->drawable.indices = nullptr;
    self->drawable.range->index_count = 0;
    self->count = 0;
}

void fn_71001b5348(UnkQuadDrawer_l1b5348* self, u32 index) {
    const u32 count = self->count;
    u32 visible = 0;
    for (u32 i = 0; i < count; ++i) {
        visible = self->quads[i].width_scale != 0 && self->quads[i].height_scale != 0;
        if (visible != 0)
            break;
    }
    if (visible == 0) {
        fn_71001b5018(reinterpret_cast<UnkSlotOwner_b260*>(self), index);
        return;
    }
    fn_71001b7158(reinterpret_cast<UnkSlotOwner_l1b7158*>(self), index);

    const UnkCornerArrays_l1b5348 arrays = self->slots[index].arrays;
    UnkDrawable_l1b5348* drawable = &self->drawable;
    if (self->has_sort_center) {
        const Vector3 center = self->sort_center;
        const f32 radius = self->sort_radius;
        self->drawable.sort_center = center;
        self->drawable.sort_radius = radius;
        self->drawable.flags |= 1;
    } else {
        self->drawable.flags &= ~1u;
    }

    u32 drawn = 0;
    u32 vertex = 0;
    const u32 mode = self->mode;
    switch (mode) {
    case 0:
        self->drawable.flags &= ~2u;
        for (u32 i = 0; i < self->count; ++i) {
            const UnkQuad_l1b5348* quad = &self->quads[i];
            if (quad->width_scale == 0 || quad->height_scale == 0)
                continue;
            f32 fade = 1.0f;
            if (self->fades_near)
                fade = LerpClamped(0.4f, 1.0f, quad->position.z * 0.05f);
            ++drawn;
            UnkV4_b47 color = MultiplyColors(quad->color, NonNegativeColor(self->tint));
            ScaleColor(color, fade);

            const s32 width_scale = quad->width_scale;
            const s32 height_scale = quad->height_scale;
            const f32 width = self->size * fabsf(static_cast<f32>(width_scale));
            const f32 height = self->size * fabsf(static_cast<f32>(height_scale));
            const f32 u0 = self->cell_width * static_cast<f32>(quad->cell_column);
            const f32 u1 = self->cell_width * static_cast<f32>(quad->cell_column + 1);
            const f32 v0 = self->cell_height * static_cast<f32>(quad->cell_row);
            const f32 v1 = self->cell_height * static_cast<f32>(quad->cell_row + 1);
            Vector3 up = self->up;
            Vector3 right = self->right;
            if (self->turned) {
                const base::math::Matrix44 turn =
                    fn_710007966c(&self->axis, static_cast<f32>(quad->turn) / 255.0f * 6.2831855f);
                up = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn), &up);
                right = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn), &right);
            }
            const Vector3 first_tangent = right;
            const Vector3 second_tangent = up;

            const Vector3 position0 = Scaled(-width, right) + quad->position + Scaled(-height, up);
            Vector3& tangent0 = arrays.tangents[vertex];
            arrays.positions[vertex] = position0;
            arrays.normals[vertex] = Vector3(0.0f, 0.0f, 1.0f);
            arrays.colors[vertex] = ToVector(color);
            arrays.uvs[vertex].x = width_scale < 0 ? u1 : u0;
            arrays.uvs[vertex].y = height_scale < 0 ? v0 : v1;
            tangent0 = first_tangent;

            const Vector3 position1 = Scaled(width, right) + quad->position + Scaled(-height, up);
            Vector3& tangent1 = arrays.tangents[vertex + 1];
            arrays.positions[vertex + 1] = position1;
            arrays.normals[vertex + 1] = Vector3(0.0f, 0.0f, 1.0f);
            arrays.colors[vertex + 1] = ToVector(color);
            arrays.uvs[vertex + 1].x = width_scale < 0 ? u0 : u1;
            arrays.uvs[vertex + 1].y = height_scale < 0 ? v0 : v1;
            tangent1 = second_tangent;

            const Vector3 position2 = Scaled(width, right) + quad->position + Scaled(height, up);
            Vector3& tangent2 = arrays.tangents[vertex + 2];
            arrays.positions[vertex + 2] = position2;
            arrays.normals[vertex + 2] = Vector3(0.0f, 0.0f, 1.0f);
            arrays.colors[vertex + 2] = ToVector(color);
            arrays.uvs[vertex + 2].x = width_scale < 0 ? u0 : u1;
            arrays.uvs[vertex + 2].y = height_scale < 0 ? v1 : v0;
            tangent2 = first_tangent;

            const Vector3 position3 = Scaled(-width, right) + quad->position + Scaled(height, up);
            Vector3& tangent3 = arrays.tangents[vertex + 3];
            arrays.positions[vertex + 3] = position3;
            arrays.normals[vertex + 3] = Vector3(0.0f, 0.0f, 1.0f);
            arrays.colors[vertex + 3] = ToVector(color);
            arrays.uvs[vertex + 3].x = width_scale < 0 ? u1 : u0;
            arrays.uvs[vertex + 3].y = height_scale < 0 ? v1 : v0;
            tangent3 = second_tangent;
            vertex += 4;
        }
        break;
    case 1:
        self->drawable.flags &= ~2u;
        for (u32 i = 0; i < self->count; ++i) {
            const UnkQuad_l1b5348* quad = &self->quads[i];
            if (quad->width_scale == 0 || quad->height_scale == 0)
                continue;
            if (drawn + 10 >= self->capacity)
                break;
            const UnkV4_b47 color = MultiplyColors(quad->color, NonNegativeColor(self->tint));
            const s32 width_scale = quad->width_scale;
            const s32 height_scale = quad->height_scale;
            const f32 width = self->size * fabsf(static_cast<f32>(width_scale));
            const f32 height = self->size * fabsf(static_cast<f32>(height_scale));
            const f32 u0 = self->cell_width * static_cast<f32>(quad->cell_column);
            const f32 u1 = self->cell_width * static_cast<f32>(quad->cell_column + 1);
            const f32 v0 = self->cell_height * static_cast<f32>(quad->cell_row);
            const f32 v1 = self->cell_height * static_cast<f32>(quad->cell_row + 1);
            const f32 u_left = width_scale < 0 ? u1 : u0;
            const f32 u_right = width_scale < 0 ? u0 : u1;
            const f32 v_bottom = height_scale < 0 ? v0 : v1;
            const f32 v_top = height_scale < 0 ? v1 : v0;
            const CVector4D opaque = {color.x, color.y, color.z, color.w};
            const CVector4D faded = {color.x, color.y, color.z, 0.0f};
            const f32 left = -width + quad->position.x;
            const f32 right = width + quad->position.x;
            const f32 bottom = -height + quad->position.y;
            const f32 top = height + quad->position.y;
            const f32 back = quad->position.z + width * -4.0f;
            const f32 front = width * 2.0f + quad->position.z;

            // Towards -z.
            const UnkFace_l1b5348 face0(arrays, vertex);
            WriteCorner(arrays, face0, 0, 0, Vector3(right, bottom, back),
                        Vector3(0.0f, 0.0f, -1.0f), faded, u_left, v_bottom);
            WriteCorner(arrays, face0, 3, 1, Vector3(left, bottom, back),
                        Vector3(0.0f, 0.0f, -1.0f), faded, u_left, v_top);
            WriteCorner(arrays, face0, 2, 2, Vector3(left, top, back),
                        Vector3(0.0f, 0.0f, -1.0f), faded, u_right, v_top);
            WriteCorner(arrays, face0, 1, 3, Vector3(right, top, back),
                        Vector3(0.0f, 0.0f, -1.0f), faded, u_right, v_bottom);
            // Towards +y.
            const UnkFace_l1b5348 face1(arrays, vertex);
            WriteCorner(arrays, face1, 0, 0, Vector3(left, top, front),
                        Vector3(0.0f, 1.0f, 0.0f), opaque, u_left, v_bottom);
            WriteCorner(arrays, face1, 3, 1, Vector3(right, top, front),
                        Vector3(0.0f, 1.0f, 0.0f), opaque, u_left, v_top);
            WriteCorner(arrays, face1, 2, 2, Vector3(right, top, back),
                        Vector3(0.0f, 1.0f, 0.0f), faded, u_right, v_top);
            WriteCorner(arrays, face1, 1, 3, Vector3(left, top, back),
                        Vector3(0.0f, 1.0f, 0.0f), faded, u_right, v_bottom);
            // Towards -y.
            const UnkFace_l1b5348 face2(arrays, vertex);
            WriteCorner(arrays, face2, 0, 0, Vector3(right, bottom, back),
                        Vector3(0.0f, -1.0f, 0.0f), faded, u_left, v_bottom);
            WriteCorner(arrays, face2, 3, 1, Vector3(right, bottom, front),
                        Vector3(0.0f, -1.0f, 0.0f), opaque, u_left, v_top);
            WriteCorner(arrays, face2, 2, 2, Vector3(left, bottom, front),
                        Vector3(0.0f, -1.0f, 0.0f), opaque, u_right, v_top);
            WriteCorner(arrays, face2, 1, 3, Vector3(left, bottom, back),
                        Vector3(0.0f, -1.0f, 0.0f), faded, u_right, v_bottom);
            // Towards -x.
            const UnkFace_l1b5348 face3(arrays, vertex);
            WriteCorner(arrays, face3, 0, 0, Vector3(left, bottom, back),
                        Vector3(-1.0f, 0.0f, 0.0f), faded, u_left, v_bottom);
            WriteCorner(arrays, face3, 3, 1, Vector3(left, bottom, front),
                        Vector3(-1.0f, 0.0f, 0.0f), opaque, u_left, v_top);
            WriteCorner(arrays, face3, 2, 2, Vector3(left, top, front),
                        Vector3(-1.0f, 0.0f, 0.0f), opaque, u_right, v_top);
            WriteCorner(arrays, face3, 1, 3, Vector3(left, top, back),
                        Vector3(-1.0f, 0.0f, 0.0f), faded, u_right, v_bottom);
            // Towards +x.
            const UnkFace_l1b5348 face4(arrays, vertex);
            WriteCorner(arrays, face4, 0, 0, Vector3(right, bottom, front),
                        Vector3(1.0f, 0.0f, 0.0f), opaque, u_left, v_bottom);
            WriteCorner(arrays, face4, 3, 1, Vector3(right, bottom, back),
                        Vector3(1.0f, 0.0f, 0.0f), faded, u_left, v_top);
            WriteCorner(arrays, face4, 2, 2, Vector3(right, top, back),
                        Vector3(1.0f, 0.0f, 0.0f), faded, u_right, v_top);
            WriteCorner(arrays, face4, 1, 3, Vector3(right, top, front),
                        Vector3(1.0f, 0.0f, 0.0f), opaque, u_right, v_bottom);
            // Towards +y.
            const UnkFace_l1b5348 face5(arrays, vertex);
            WriteCorner(arrays, face5, 0, 0, Vector3(left, top, front),
                        Vector3(0.0f, 1.0f, 0.0f), opaque, u_left, v_bottom);
            WriteCorner(arrays, face5, 3, 1, Vector3(left, top, back),
                        Vector3(0.0f, 1.0f, 0.0f), faded, u_left, v_top);
            WriteCorner(arrays, face5, 2, 2, Vector3(right, top, back),
                        Vector3(0.0f, 1.0f, 0.0f), faded, u_right, v_top);
            WriteCorner(arrays, face5, 1, 3, Vector3(right, top, front),
                        Vector3(0.0f, 1.0f, 0.0f), opaque, u_right, v_bottom);
            // Towards -y.
            const UnkFace_l1b5348 face6(arrays, vertex);
            WriteCorner(arrays, face6, 0, 0, Vector3(right, bottom, back),
                        Vector3(0.0f, -1.0f, 0.0f), faded, u_left, v_bottom);
            WriteCorner(arrays, face6, 3, 1, Vector3(left, bottom, back),
                        Vector3(0.0f, -1.0f, 0.0f), faded, u_left, v_top);
            WriteCorner(arrays, face6, 2, 2, Vector3(left, bottom, front),
                        Vector3(0.0f, -1.0f, 0.0f), opaque, u_right, v_top);
            WriteCorner(arrays, face6, 1, 3, Vector3(right, bottom, front),
                        Vector3(0.0f, -1.0f, 0.0f), opaque, u_right, v_bottom);
            // Towards -x.
            const UnkFace_l1b5348 face7(arrays, vertex);
            WriteCorner(arrays, face7, 0, 0, Vector3(left, bottom, back),
                        Vector3(-1.0f, 0.0f, 0.0f), faded, u_left, v_bottom);
            WriteCorner(arrays, face7, 3, 1, Vector3(left, top, back),
                        Vector3(-1.0f, 0.0f, 0.0f), faded, u_left, v_top);
            WriteCorner(arrays, face7, 2, 2, Vector3(left, top, front),
                        Vector3(-1.0f, 0.0f, 0.0f), opaque, u_right, v_top);
            WriteCorner(arrays, face7, 1, 3, Vector3(left, bottom, front),
                        Vector3(-1.0f, 0.0f, 0.0f), opaque, u_right, v_bottom);
            // Towards +x.
            const UnkFace_l1b5348 face8(arrays, vertex);
            WriteCorner(arrays, face8, 0, 0, Vector3(right, bottom, front),
                        Vector3(1.0f, 0.0f, 0.0f), opaque, u_left, v_bottom);
            WriteCorner(arrays, face8, 3, 1, Vector3(right, top, front),
                        Vector3(1.0f, 0.0f, 0.0f), opaque, u_left, v_top);
            WriteCorner(arrays, face8, 2, 2, Vector3(right, top, back),
                        Vector3(1.0f, 0.0f, 0.0f), faded, u_right, v_top);
            WriteCorner(arrays, face8, 1, 3, Vector3(right, bottom, back),
                        Vector3(1.0f, 0.0f, 0.0f), faded, u_right, v_bottom);
            // Towards +z.
            const UnkFace_l1b5348 face9(arrays, vertex);
            WriteCorner(arrays, face9, 0, 0, Vector3(left, bottom, front),
                        Vector3(0.0f, 0.0f, 1.0f), opaque, u_left, v_bottom);
            WriteCorner(arrays, face9, 3, 1, Vector3(left, top, front),
                        Vector3(0.0f, 0.0f, 1.0f), opaque, u_left, v_top);
            WriteCorner(arrays, face9, 2, 2, Vector3(right, top, front),
                        Vector3(0.0f, 0.0f, 1.0f), opaque, u_right, v_top);
            WriteCorner(arrays, face9, 1, 3, Vector3(right, bottom, front),
                        Vector3(0.0f, 0.0f, 1.0f), opaque, u_right, v_bottom);
            drawn += 10;
        }
        break;
    case 2:
    case 3:
        self->drawable.flags |= 2;
        for (u32 i = 0; i < self->count; ++i) {
            const UnkQuad_l1b5348* quad = &self->quads[i];
            if (quad->width_scale == 0 || quad->height_scale == 0)
                continue;
            const UnkColor4f_076920 quad_tint =
                mode == 3 ? fn_7100076920(quad->packed_tint) : UnkColor4f_076920(1.0f, 1.0f, 1.0f, 1.0f);
            const CVector4D* corner_tint = reinterpret_cast<const CVector4D*>(&quad_tint);
            const UnkV4_b47 color = MultiplyColors(quad->color, NonNegativeColor(self->tint));

            const s32 width_scale = quad->width_scale;
            const s32 height_scale = quad->height_scale;
            const f32 width = self->size * fabsf(static_cast<f32>(width_scale));
            const f32 height = self->size * fabsf(static_cast<f32>(height_scale));
            const f32 u0 = self->cell_width * static_cast<f32>(quad->cell_column);
            const f32 u1 = self->cell_width * static_cast<f32>(quad->cell_column + 1);
            const f32 v0 = self->cell_height * static_cast<f32>(quad->cell_row);
            const f32 v1 = self->cell_height * static_cast<f32>(quad->cell_row + 1);

            const Vector3& position = quad->position;
            arrays.centers[vertex] = position;
            arrays.positions[vertex] = Vector3(-width, -height, 0.0f) + position;
            arrays.normals[vertex] = Vector3(0.0f, 0.0f, 1.0f);
            arrays.colors[vertex] = ToVector(color);
            arrays.uvs[vertex].x = width_scale < 0 ? u1 : u0;
            arrays.uvs[vertex].y = height_scale < 0 ? v0 : v1;
            if (mode == 3)
                fn_710007b518(&arrays.tints[vertex], corner_tint);

            arrays.centers[vertex + 1] = position;
            arrays.positions[vertex + 1] = Vector3(width, -height, 0.0f) + position;
            arrays.normals[vertex + 1] = Vector3(0.0f, 0.0f, 1.0f);
            arrays.colors[vertex + 1] = ToVector(color);
            arrays.uvs[vertex + 1].x = width_scale < 0 ? u0 : u1;
            arrays.uvs[vertex + 1].y = height_scale < 0 ? v0 : v1;
            if (mode == 3)
                fn_710007b518(&arrays.tints[vertex + 1], corner_tint);

            arrays.centers[vertex + 2] = position;
            arrays.positions[vertex + 2] = Vector3(width, height, 0.0f) + position;
            arrays.normals[vertex + 2] = Vector3(0.0f, 0.0f, 1.0f);
            arrays.colors[vertex + 2] = ToVector(color);
            arrays.uvs[vertex + 2].x = width_scale < 0 ? u0 : u1;
            arrays.uvs[vertex + 2].y = height_scale < 0 ? v1 : v0;
            if (mode == 3)
                fn_710007b518(&arrays.tints[vertex + 2], corner_tint);

            arrays.centers[vertex + 3] = position;
            arrays.positions[vertex + 3] = Vector3(-width, height, 0.0f) + position;
            arrays.normals[vertex + 3] = Vector3(0.0f, 0.0f, 1.0f);
            arrays.colors[vertex + 3] = ToVector(color);
            arrays.uvs[vertex + 3].x = width_scale < 0 ? u1 : u0;
            arrays.uvs[vertex + 3].y = height_scale < 0 ? v1 : v0;
            ++drawn;
            if (mode == 3)
                fn_710007b518(&arrays.tints[vertex + 3], corner_tint);
            vertex += 4;
        }
        break;
    }

    if (drawn == 0) {
        Hide(self, drawable);
        return;
    }

    self->drawable.vertices = self->slots[self->current].vertices;
    fn_710019ab0c(reinterpret_cast<UnkStruct_710019ab0c*>(drawable));
    UnkObj_71001541a0* indices = self->slots[self->current].indices;
    self->shown = true;
    self->drawable.indices = indices;
    self->slots[index].corner_count = vertex;

    const u32 corners = self->capacity * 4;
    const u32 vector_size = corners * sizeof(Vector3);
    const u32 uv_size = corners * sizeof(CVector2D);
    const u32 color_size = corners * sizeof(CVector4D);
    const u32 uv_offset = vector_size * 2;
    const u32 color_offset = uv_offset + uv_size;
    UnkGfxBuffer252* buffer = self->slots[index].vertices;
    fn_7100161d70(buffer);
    fn_7100161e60(buffer, 0, 0, 0, fn_71001622f0(3, 3), arrays.positions, vector_size, 0);
    fn_7100161e60(buffer, 1, 0, vector_size, fn_71001622f0(3, 3), arrays.normals, vector_size, 0);
    fn_7100161e60(buffer, 2, 0, uv_offset, fn_71001622f0(2, 3), arrays.uvs, uv_size, 0);
    fn_7100161e60(buffer, 5, 0, color_offset, fn_71001622f0(4, 3), arrays.colors, color_size, 0);
    switch (self->mode) {
    case 3: {
        const u32 center_offset = color_offset + color_size * 2;
        const u32 tint_offset = color_offset + color_size;
        fn_7100161e60(buffer, 9, 0, tint_offset, fn_71001622f0(4, 3), arrays.tints, color_size, 0);
        fn_7100161e60(buffer, 12, 0, center_offset, fn_71001622f0(3, 3), arrays.centers, vector_size, 0);
        break;
    }
    case 2:
        fn_7100161e60(buffer, 12, 0, color_offset + color_size, fn_71001622f0(3, 3), arrays.centers, vector_size, 0);
        break;
    case 0:
        if (self->turned)
            fn_7100161e60(buffer, 8, 0, color_offset + color_size, fn_71001622f0(3, 3), arrays.tangents, vector_size,
                          0);
        break;
    }
    fn_7100161dc0(buffer);
    self->drawable.range->index_count = drawn * 6;
}
