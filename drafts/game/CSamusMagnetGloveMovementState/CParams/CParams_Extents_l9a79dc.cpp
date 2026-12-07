// CSamusMagnetGloveMovementState::CParams unit: widens a box along a direction by how far the magnet
// surface reaches, by the slope of the polygon edges around the given edge. Names and layouts are placeholders.
#include <math.h>

#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygon108.h"
#include "types.h"

struct UnkMagnetParams_l9a79dc;

struct UnkBox_l9a79dc {
    f32 x0, y0, x1, y1;
};

struct UnkExtents_l9a79dc {
    f32 x0, y0, x1, y1;
    f32 field_0x10;

    UnkExtents_l9a79dc(const UnkBox_l9a79dc& b) : x0(b.x0), y0(b.y0), x1(b.x1), y1(b.y1), field_0x10(-1.0f) {}
    UnkExtents_l9a79dc(f32 ax, f32 ay, f32 bx, f32 by) : x0(ax), y0(ay), x1(bx), y1(by), field_0x10(-1.0f) {}
};

__attribute__((visibility("hidden"))) extern base::math::CVector2D g_unk_710164b3c0;

u32 fn_71001186d8(const UnkPolygon108* poly, u32 index, const base::math::CVector2D* v);

static inline const base::math::CVector2D& Pt(const UnkPolyPoint108* p) {
    return *reinterpret_cast<const base::math::CVector2D*>(p);
}

// The unit normal of edge `i`, which runs to the next point (wrapping after the last).
static inline UnkVec2Result EdgeNormal(const UnkPolygon108* poly, u32 i) {
    UnkPolyPoint108* points = poly->points;
    UnkPolyPoint108* next = (i == poly->count - 1) ? points : &points[i + 1];
    UnkSegment2D seg(Pt(&points[i]), Pt(next));
    return fn_7100125e78(&seg);
}

static inline bool Near(f32 a, f32 b) {
    return a + 0.1f >= b && a - 0.1f <= b;
}

static inline f32 Dot(const UnkVec2Result& v, f32 x, f32 y) {
    return v.x * x + v.y * y;
}

UnkExtents_l9a79dc fn_71009a79dc(const UnkMagnetParams_l9a79dc* self, const UnkBox_l9a79dc& box,
                                 const UnkPolygon108* poly, u32 index, const base::math::CVector2D& dir) {
    UnkExtents_l9a79dc result(box);
    u32 side = fn_71001186d8(poly, index, &g_unk_710164b3c0);
    f32 offset = box.y0 < box.y1 ? -13.5f : 13.5f;
    f32 front = offset + 50.0f;
    f32 back = 50.0f - offset;
    const f32 quarterPi = 0.7853982f;

    if ((side & ~2u) == 0) {  // on the edge (0) or level with it (2)
        if (poly->open || index < poly->EdgeCount() - 1) {
            u32 next = index == poly->EdgeCount() - 1 ? 0 : index + 1;
            UnkVec2Result n = EdgeNormal(poly, next);
            if (!Near(fabsf(Dot(n, 1.0f, 0.0f)), 1.0f)) {
                f32 up = Dot(n, 0.0f, -1.0f);
                if (Near(up, 1.0f))
                    back = 100.0f;
                else if (Near(acosf(up), quarterPi))
                    back = 58.0f;
            }
        }
        if (index != 0 || poly->open) {
            u32 prev = index == 0 ? poly->EdgeCount() - 1 : index - 1;
            UnkVec2Result n = EdgeNormal(poly, prev);
            if (!Near(fabsf(Dot(n, 1.0f, 0.0f)), 1.0f)) {
                f32 up = Dot(n, 0.0f, -1.0f);
                if (Near(up, 1.0f))
                    front = 36.5f;
                else if (Near(acosf(up), quarterPi))
                    front = 36.5f;
            }
        }
    } else {
        if (index != 0 || poly->open) {
            u32 prev = index == 0 ? poly->EdgeCount() - 1 : index - 1;
            UnkVec2Result n = EdgeNormal(poly, prev);
            if (!Near(fabsf(Dot(n, 1.0f, 0.0f)), 1.0f)) {
                f32 up = Dot(n, 0.0f, -1.0f);
                if (Near(up, 1.0f))
                    front = 100.0f;
                else if (Near(acosf(up), quarterPi))
                    front = 58.0f;
            }
        }
        if (poly->open || index < poly->EdgeCount() - 1) {
            u32 next = index == poly->EdgeCount() - 1 ? 0 : index + 1;
            UnkVec2Result n = EdgeNormal(poly, next);
            if (!Near(fabsf(Dot(n, 1.0f, 0.0f)), 1.0f)) {
                f32 up = Dot(n, 0.0f, -1.0f);
                if (Near(up, 1.0f))
                    back = 36.5f;
                else if (Near(acosf(up), quarterPi))
                    back = 36.5f;
            }
        }
    }

    result = UnkExtents_l9a79dc(front * dir.x + box.x0, front * dir.y + box.y0, box.x1 - back * dir.x,
                                box.y1 - back * dir.y);
    return result;
}
