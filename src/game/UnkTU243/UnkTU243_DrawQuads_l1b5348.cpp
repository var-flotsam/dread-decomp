// Unit 243: fills one slot's vertex arrays from a billboard's visible quads (flat quads, quads given by their centre,
// or a box of ten faces for each), hands them to the slot's vertex buffer and makes the drawable use that slot.
#include <math.h>

#include "base/color/CColor4F.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU182.h"
#include "game/UnkTU221.h"
#include "game/UnkTU54.h"
#include "game/UnkV4_b47.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector2D;
using base::math::CVector4D;
using base::math::Matrix44;
using base::math::UnkVector4D;
using base::math::Vector3;

struct UnkSlotOwner_b260;
struct UnkSlotOwner_l1b7158;
struct UnkObj_71001541a0;

UnkV4_b47 fn_71000307d0(const UnkV4_b47* a, const UnkV4_b47* b);
base::color::CColor4F fn_7100076920(u32 packed);
void fn_71001b5018(UnkSlotOwner_b260* self, u32 index);
void fn_71001b7158(UnkSlotOwner_l1b7158* self, u32 index);

// One quad: its corners lie around `position`, off it by the billboard's size times the scales. A quad with a zero
// scale is not drawn; a negative scale mirrors the texture's cell.
struct UnkQuad_l1b5348 {
    Vector3 position;
    UnkV4_b47 color;   // 0xc
    u32 field_0x1c;    // a packed colour, read in mode 3 only
    u8 cell_column;    // 0x20
    u8 cell_row;       // 0x21
    s8 width_scale;    // 0x22
    s8 height_scale;   // 0x23
    u8 turn;           // 0x24: 255 is a full turn
    u8 pad_0x25[3];
};
static_assert(sizeof(UnkQuad_l1b5348) == 0x28, "UnkQuad_l1b5348 layout");

// The arrays of one slot, one element per corner.
struct UnkCornerArrays_l1b5348 {
    Vector3* positions;
    Vector3* centers;       // modes 2 and 3 only
    Vector3* normals;       // 0x10
    Vector3* field_0x18;    // filled in mode 0 only
    CVector2D* uvs;         // 0x20
    CVector4D* colors;
    CVector4D* field_0x30;  // mode 3 only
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
    Vector3 field_0x114;
    f32 field_0x120;
    u32 flags;  // 0x124: bit 0, the point and the number above are set; bit 1, the corners are given by their centre
};
static_assert(sizeof(UnkDrawable_l1b5348) == 0x128, "UnkDrawable_l1b5348 layout");

struct UnkQuadDrawer_l1b5348 {
    u8 pad_0x0[0x80];
    UnkDrawable_l1b5348 drawable;  // 0x80
    u8 pad_0x1a8[0x1cc - 0x1a8];
    bool field_0x1cc;  // whether there was a quad to draw
    u8 pad_0x1cd[3];
    UnkQuad_l1b5348* quads;    // 0x1d0
    u32 count;                 // 0x1d8
    u32 capacity;              // 0x1dc
    UnkSlot_l1b5348 slots[2];  // 0x1e0
    u32 current;               // 0x280: the slot drawn now
    f32 cell_width;            // 0x284
    f32 cell_height;           // 0x288
    f32 size;                  // 0x28c
    u8 pad_0x290[0x2f4 - 0x290];
    u32 mode;  // 0x2f4
    u8 pad_0x2f8[4];
    UnkV4_b47 color;  // 0x2fc: multiplies every quad's
    u8 pad_0x30c[0x33c - 0x30c];
    Vector3 axis;         // 0x33c: what a quad turns about
    Vector3 height_axis;  // 0x348
    Vector3 width_axis;   // 0x354
    Vector3 field_0x360;
    f32 field_0x36c;
    u8 pad_0x370[2];
    bool turned;  // 0x372
    u8 pad_0x373;
    bool field_0x374;  // whether 0x360 and 0x36c are set
    bool field_0x375;  // darkens the quads whose position's z is under 20
};
static_assert(__builtin_offsetof(UnkQuadDrawer_l1b5348, slots) == 0x1e0, "UnkQuadDrawer_l1b5348 layout");
static_assert(__builtin_offsetof(UnkQuadDrawer_l1b5348, mode) == 0x2f4, "UnkQuadDrawer_l1b5348 layout");
static_assert(__builtin_offsetof(UnkQuadDrawer_l1b5348, field_0x375) == 0x375, "UnkQuadDrawer_l1b5348 layout");

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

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

static inline UnkVector4D ToVector(const UnkV4_b47& color) {
    return UnkVector4D(color.x, color.y, color.z, color.w);
}

// One corner's place in a slot's arrays.
struct UnkCorner_l1b5348 {
    Vector3& position;
    Vector3& center;
    Vector3& normal;
    Vector3& field_0x18;
    CVector2D& uv;
    CVector4D& color;
    CVector4D& field_0x30;

    UnkCorner_l1b5348(const UnkCornerArrays_l1b5348& arrays, u32 index)
        : position(arrays.positions[index]),
          center(arrays.centers[index]),
          normal(arrays.normals[index]),
          field_0x18(arrays.field_0x18[index]),
          uv(arrays.uvs[index]),
          color(arrays.colors[index]),
          field_0x30(arrays.field_0x30[index]) {}

    // A flat quad faces z.
    void SetFlat(const UnkV4_b47& flat_color) const {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 1.0f;
        color = ToVector(flat_color);
    }
};

// The four corners of a box's face. The positions are stored in another order than the rest.
struct UnkFace_l1b5348 {
    UnkCorner_l1b5348 corner0;
    UnkCorner_l1b5348 corner1;
    UnkCorner_l1b5348 corner2;
    UnkCorner_l1b5348 corner3;

    UnkFace_l1b5348(const UnkCornerArrays_l1b5348& arrays, u32 first)
        : corner0(arrays, first), corner1(arrays, first + 1), corner2(arrays, first + 2), corner3(arrays, first + 3) {}
};

static inline void SetBox(const UnkCorner_l1b5348& place, const UnkCorner_l1b5348& corner, const Vector3& position,
                          const Vector3& normal, const CVector4D& color, f32 u, f32 v) {
    place.position = position;
    corner.normal = normal;
    fn_710007b518(&corner.color, &color);
    corner.uv = CVector2D{u, v};
}

static inline void Hide(UnkQuadDrawer_l1b5348* self, UnkDrawable_l1b5348* drawable) {
    self->field_0x1cc = false;
    self->drawable.vertices = nullptr;
    fn_710019ab0c(reinterpret_cast<UnkStruct_710019ab0c*>(drawable));
    self->drawable.indices = nullptr;
    self->drawable.range->index_count = 0;
    self->count = 0;
}

// NON_MATCHING(minor): in mode 1, the registers of the row height and the position's z (s4 and s3) are swapped.
void fn_71001b5348(UnkQuadDrawer_l1b5348* self, u32 index) {
    u32 visible = 0;
    for (u32 i = 0; i < self->count && visible == 0; ++i) {
        if (self->quads[i].width_scale != 0 && self->quads[i].height_scale != 0)
            visible = 1;
    }
    if (visible == 0) {
        fn_71001b5018(reinterpret_cast<UnkSlotOwner_b260*>(self), index);
        return;
    }
    fn_71001b7158(reinterpret_cast<UnkSlotOwner_l1b7158*>(self), index);

    const UnkCornerArrays_l1b5348 arrays = self->slots[index].arrays;
    UnkDrawable_l1b5348* drawable = &self->drawable;
    if (self->field_0x374) {
        const Vector3 point = self->field_0x360;
        const f32 number = self->field_0x36c;
        self->drawable.field_0x114 = point;
        self->drawable.field_0x120 = number;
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
            f32 light = 1.0f;
            if (self->field_0x375)
                light = LerpClamped(0.4f, 1.0f, quad->position.z * 0.05f);
            ++drawn;
            UnkV4_b47 color = MultiplyColors(quad->color, NonNegativeColor(self->color));
            ScaleColor(color, light);

            const s32 width_scale = quad->width_scale;
            const s32 height_scale = quad->height_scale;
            const f32 width = self->size * fabsf(static_cast<f32>(width_scale));
            const f32 height = self->size * fabsf(static_cast<f32>(height_scale));
            const f32 u0 = self->cell_width * static_cast<f32>(quad->cell_column);
            const f32 u1 = self->cell_width * static_cast<f32>(quad->cell_column + 1);
            const f32 v0 = self->cell_height * static_cast<f32>(quad->cell_row);
            const f32 v1 = self->cell_height * static_cast<f32>(quad->cell_row + 1);
            Vector3 height_axis = self->height_axis;
            Vector3 width_axis = self->width_axis;
            if (self->turned) {
                const Matrix44 turn = fn_710007966c(&self->axis, static_cast<f32>(quad->turn) / 255.0f * 6.2831855f);
                height_axis = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn),
                                                                          &height_axis);
                width_axis = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn),
                                                                         &width_axis);
            }
            const Vector3 even_corner = width_axis;
            const Vector3 odd_corner = height_axis;

            const UnkCorner_l1b5348 corner0(arrays, vertex);
            corner0.position = -width * width_axis + quad->position + -height * height_axis;
            corner0.SetFlat(color);
            corner0.uv = CVector2D{width_scale < 0 ? u1 : u0, height_scale < 0 ? v0 : v1};
            corner0.field_0x18 = even_corner;
            const UnkCorner_l1b5348 corner1(arrays, vertex + 1);
            corner1.position = width * width_axis + quad->position + -height * height_axis;
            corner1.SetFlat(color);
            corner1.uv = CVector2D{width_scale < 0 ? u0 : u1, height_scale < 0 ? v0 : v1};
            corner1.field_0x18 = odd_corner;
            const UnkCorner_l1b5348 corner2(arrays, vertex + 2);
            corner2.position = width * width_axis + quad->position + height * height_axis;
            corner2.SetFlat(color);
            corner2.uv = CVector2D{width_scale < 0 ? u0 : u1, height_scale < 0 ? v1 : v0};
            corner2.field_0x18 = even_corner;
            const UnkCorner_l1b5348 corner3(arrays, vertex + 3);
            corner3.position = -width * width_axis + quad->position + height * height_axis;
            corner3.SetFlat(color);
            corner3.uv = CVector2D{width_scale < 0 ? u1 : u0, height_scale < 0 ? v1 : v0};
            corner3.field_0x18 = odd_corner;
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
            const UnkV4_b47 color = MultiplyColors(quad->color, NonNegativeColor(self->color));
            const s32 width_scale = quad->width_scale;
            const s32 height_scale = quad->height_scale;
            const f32 width = self->size * fabsf(static_cast<f32>(width_scale));
            const f32 height = self->size * fabsf(static_cast<f32>(height_scale));
            const f32 u0 = self->cell_width * static_cast<f32>(quad->cell_column);
            const f32 u1 = self->cell_width * static_cast<f32>(quad->cell_column + 1);
            const f32 right = width + quad->position.x;
            const f32 u_right = width_scale < 0 ? u0 : u1;
            const f32 left = -width + quad->position.x;
            const f32 v0 = self->cell_height * static_cast<f32>(quad->cell_row);
            const f32 v1 = self->cell_height * static_cast<f32>(quad->cell_row + 1);
            const f32 v_bottom = height_scale < 0 ? v0 : v1;
            const f32 v_top = height_scale < 0 ? v1 : v0;
            const f32 bottom = -height + quad->position.y;
            const f32 top = height + quad->position.y;
            const f32 back = quad->position.z + width * -4.0f;
            const f32 front = width * 2.0f + quad->position.z;
            const f32 u_left = width_scale < 0 ? u1 : u0;
            const CVector4D opaque = {color.x, color.y, color.z, color.w};
            const CVector4D faded = {color.x, color.y, color.z, 0.0f};

            {
                // Towards -z.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(right, bottom, back),
                       Vector3(0.0f, 0.0f, -1.0f), faded, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(left, bottom, back),
                       Vector3(0.0f, 0.0f, -1.0f), faded, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(left, top, back),
                       Vector3(0.0f, 0.0f, -1.0f), faded, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(right, top, back),
                       Vector3(0.0f, 0.0f, -1.0f), faded, u_right, v_bottom);
            }
            {
                // Towards y.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(left, top, front),
                       Vector3(0.0f, 1.0f, 0.0f), opaque, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(right, top, front),
                       Vector3(0.0f, 1.0f, 0.0f), opaque, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(right, top, back),
                       Vector3(0.0f, 1.0f, 0.0f), faded, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(left, top, back),
                       Vector3(0.0f, 1.0f, 0.0f), faded, u_right, v_bottom);
            }
            {
                // Towards -y.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(right, bottom, back),
                       Vector3(0.0f, -1.0f, 0.0f), faded, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(right, bottom, front),
                       Vector3(0.0f, -1.0f, 0.0f), opaque, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(left, bottom, front),
                       Vector3(0.0f, -1.0f, 0.0f), opaque, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(left, bottom, back),
                       Vector3(0.0f, -1.0f, 0.0f), faded, u_right, v_bottom);
            }
            {
                // Towards -x.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(left, bottom, back),
                       Vector3(-1.0f, 0.0f, 0.0f), faded, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(left, bottom, front),
                       Vector3(-1.0f, 0.0f, 0.0f), opaque, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(left, top, front),
                       Vector3(-1.0f, 0.0f, 0.0f), opaque, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(left, top, back),
                       Vector3(-1.0f, 0.0f, 0.0f), faded, u_right, v_bottom);
            }
            {
                // Towards x.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(right, bottom, front),
                       Vector3(1.0f, 0.0f, 0.0f), opaque, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(right, bottom, back),
                       Vector3(1.0f, 0.0f, 0.0f), faded, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(right, top, back),
                       Vector3(1.0f, 0.0f, 0.0f), faded, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(right, top, front),
                       Vector3(1.0f, 0.0f, 0.0f), opaque, u_right, v_bottom);
            }
            {
                // Towards y.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(left, top, front),
                       Vector3(0.0f, 1.0f, 0.0f), opaque, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(left, top, back),
                       Vector3(0.0f, 1.0f, 0.0f), faded, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(right, top, back),
                       Vector3(0.0f, 1.0f, 0.0f), faded, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(right, top, front),
                       Vector3(0.0f, 1.0f, 0.0f), opaque, u_right, v_bottom);
            }
            {
                // Towards -y.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(right, bottom, back),
                       Vector3(0.0f, -1.0f, 0.0f), faded, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(left, bottom, back),
                       Vector3(0.0f, -1.0f, 0.0f), faded, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(left, bottom, front),
                       Vector3(0.0f, -1.0f, 0.0f), opaque, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(right, bottom, front),
                       Vector3(0.0f, -1.0f, 0.0f), opaque, u_right, v_bottom);
            }
            {
                // Towards -x.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(left, bottom, back),
                       Vector3(-1.0f, 0.0f, 0.0f), faded, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(left, top, back),
                       Vector3(-1.0f, 0.0f, 0.0f), faded, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(left, top, front),
                       Vector3(-1.0f, 0.0f, 0.0f), opaque, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(left, bottom, front),
                       Vector3(-1.0f, 0.0f, 0.0f), opaque, u_right, v_bottom);
            }
            {
                // Towards x.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(right, bottom, front),
                       Vector3(1.0f, 0.0f, 0.0f), opaque, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(right, top, front),
                       Vector3(1.0f, 0.0f, 0.0f), opaque, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(right, top, back),
                       Vector3(1.0f, 0.0f, 0.0f), faded, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(right, bottom, back),
                       Vector3(1.0f, 0.0f, 0.0f), faded, u_right, v_bottom);
            }
            {
                // Towards z.
                const UnkFace_l1b5348 face(arrays, vertex);
                vertex += 4;
                SetBox(face.corner0, face.corner0, Vector3(left, bottom, front),
                       Vector3(0.0f, 0.0f, 1.0f), opaque, u_left, v_bottom);
                SetBox(face.corner3, face.corner1, Vector3(left, top, front),
                       Vector3(0.0f, 0.0f, 1.0f), opaque, u_left, v_top);
                SetBox(face.corner2, face.corner2, Vector3(right, top, front),
                       Vector3(0.0f, 0.0f, 1.0f), opaque, u_right, v_top);
                SetBox(face.corner1, face.corner3, Vector3(right, bottom, front),
                       Vector3(0.0f, 0.0f, 1.0f), opaque, u_right, v_bottom);
            }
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
            const CColor4F extra_color =
                mode == 3 ? fn_7100076920(quad->field_0x1c) : CColor4F(1.0f, 1.0f, 1.0f, 1.0f);
            const CVector4D* extra = reinterpret_cast<const CVector4D*>(&extra_color);
            const UnkV4_b47 color = MultiplyColors(quad->color, NonNegativeColor(self->color));

            const s32 width_scale = quad->width_scale;
            const s32 height_scale = quad->height_scale;
            const f32 width = self->size * fabsf(static_cast<f32>(width_scale));
            const f32 height = self->size * fabsf(static_cast<f32>(height_scale));
            const f32 u0 = self->cell_width * static_cast<f32>(quad->cell_column);
            const f32 u1 = self->cell_width * static_cast<f32>(quad->cell_column + 1);
            const f32 v0 = self->cell_height * static_cast<f32>(quad->cell_row);
            const f32 v1 = self->cell_height * static_cast<f32>(quad->cell_row + 1);

            ++drawn;
            const UnkCorner_l1b5348 corner0(arrays, vertex);
            corner0.center = quad->position;
            corner0.position = Vector3(-width, -height, 0.0f) + quad->position;
            corner0.SetFlat(color);
            corner0.uv = CVector2D{width_scale < 0 ? u1 : u0, height_scale < 0 ? v0 : v1};
            if (mode == 3)
                fn_710007b518(&corner0.field_0x30, extra);
            const UnkCorner_l1b5348 corner1(arrays, vertex + 1);
            corner1.center = quad->position;
            corner1.position = Vector3(width, -height, 0.0f) + quad->position;
            corner1.SetFlat(color);
            corner1.uv = CVector2D{width_scale < 0 ? u0 : u1, height_scale < 0 ? v0 : v1};
            if (mode == 3)
                fn_710007b518(&corner1.field_0x30, extra);
            const UnkCorner_l1b5348 corner2(arrays, vertex + 2);
            corner2.center = quad->position;
            corner2.position = Vector3(width, height, 0.0f) + quad->position;
            corner2.SetFlat(color);
            corner2.uv = CVector2D{width_scale < 0 ? u0 : u1, height_scale < 0 ? v1 : v0};
            if (mode == 3)
                fn_710007b518(&corner2.field_0x30, extra);
            const UnkCorner_l1b5348 corner3(arrays, vertex + 3);
            corner3.center = quad->position;
            corner3.position = Vector3(-width, height, 0.0f) + quad->position;
            corner3.SetFlat(color);
            corner3.uv = CVector2D{width_scale < 0 ? u1 : u0, height_scale < 0 ? v1 : v0};
            if (mode == 3)
                fn_710007b518(&corner3.field_0x30, extra);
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
    self->field_0x1cc = true;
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
        const u32 extra_offset = color_offset + color_size;
        fn_7100161e60(buffer, 9, 0, extra_offset, fn_71001622f0(4, 3), arrays.field_0x30, color_size, 0);
        fn_7100161e60(buffer, 12, 0, center_offset, fn_71001622f0(3, 3), arrays.centers, vector_size, 0);
        break;
    }
    case 2:
        fn_7100161e60(buffer, 12, 0, color_offset + color_size, fn_71001622f0(3, 3), arrays.centers, vector_size, 0);
        break;
    case 0:
        if (self->turned)
            fn_7100161e60(buffer, 8, 0, color_offset + color_size, fn_71001622f0(3, 3), arrays.field_0x18, vector_size,
                          0);
        break;
    }
    fn_7100161dc0(buffer);
    self->drawable.range->index_count = drawn * 6;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
