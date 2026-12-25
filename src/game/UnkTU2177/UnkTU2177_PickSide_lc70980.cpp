// Unit 2177: decides on which side of a path a mover passes, from how two edges point along the mover's axes;
// when both run straight along it, walks the path until an edge turns away. Sets one of two flags and returns
// true, or returns false when neither side is taken.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkSideMover_lc70980 {
    u8 pad_0x0[0x150];
    CVector2D pos;     // 0x150
    CVector2D axis_x;  // 0x158
    CVector2D axis_y;  // 0x160
};

static inline bool Near(f32 value, f32 target, f32 tolerance) {
    return value - tolerance <= target && value + tolerance >= target;
}

// x * scale rounded to a whole number, times `step`.
static inline f32 RoundTo(f32 x, f32 scale, f32 step) {
    f32 scaled = x * scale;
    return (scaled >= 0.0f ? floorf(scaled + 0.5f) : ceilf(scaled - 0.5f)) * step;
}

// x rounded to a millionth near +-1, to a thousandth elsewhere.
static inline f32 Quantize(f32 x) {
    if (x > 0.97f || x < -0.97f)
        return RoundTo(x, 1000000.0f, 0.000001f);
    return RoundTo(x, 1000.0f, 0.001f);
}

// The edge after edge i, wrapping to the first after the last.
static inline u32 NextEdge(const UnkPolygon2D* path, u32 i) {
    return i == polygon_edges::EdgeCount(path) - 1 ? 0 : i + 1;
}

// The direction from the mover to the edge's end, measured along the mover's two axes.
static inline CVector2D Heading(const UnkSideMover_lc70980* self, const UnkSegment2D& edge) {
    f32 dx = edge.end.x - self->pos.x;
    f32 dy = edge.end.y - self->pos.y;
    f32 length = sqrtf(dx * dx + dy * dy);
    if (length != 0.0f) {
        dx /= length;
        dy /= length;
    }
    return {Quantize(dx * self->axis_x.x + dy * self->axis_x.y), Quantize(dx * self->axis_y.x + dy * self->axis_y.y)};
}

static inline bool Take(bool* side) {
    *side = true;
    return true;
}

bool fn_7100c70980(UnkSideMover_lc70980* self, bool reversed, UnkPolygon2D* path, u32 index, bool* out_a,
                   bool* out_b, f32 v, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 k) {
    if (v != a && v != b) {
        if (g <= k)
            return Take(out_a);
        if (h <= k)
            return Take(out_b);
        if (reversed)
            return Take(out_a);
        return Take(out_b);
    }
    if (reversed) {
        if (Near(v, -1.0f, 0.0001f)) {
            bool c_near = Near(c, -1.0f, 0.0001f);
            bool d_near = Near(d, -1.0f, 0.0001f);
            if (c_near) {
                if (d_near) {
                    // Both run straight along the first axis: follow the path until an edge
                    // turns away, at most once round.
                    index = NextEdge(path, index);
                    UnkSegment2D first = polygon_edges::EdgeAt(path, index);
                    index = NextEdge(path, index);
                    UnkSegment2D edge = polygon_edges::EdgeAt(path, index);
                    CVector2D heading = Heading(self, edge);
                    while (Near(heading.x, -1.0f, 0.000001f) &&
                           (first.start.x - g_unk_7101647774 > edge.start.x ||
                            first.start.x + g_unk_7101647774 < edge.start.x ||
                            first.start.y - g_unk_7101647774 > edge.start.y ||
                            first.start.y + g_unk_7101647774 < edge.start.y)) {
                        index = NextEdge(path, index);
                        UnkSegment2D next = polygon_edges::EdgeAt(path, index);
                        fn_7100125b44(&edge, &next);
                        heading = Heading(self, edge);
                    }
                    return Take(heading.y > 0.0f ? out_a : out_b);
                }
                if (f < 0.0f)
                    return Take(out_a);
                return Take(out_b);
            }
            if (d_near) {
                if (e > 0.0f)
                    return Take(out_a);
                return Take(out_b);
            }
            if (e > 0.0f)
                return Take(out_a);
            return Take(out_b);
        }
        if (c < v && d < v)
            return false;
        bool both = e >= 0.0f && f >= 0.0f;
        if (c >= v) {
            if (both) {
                if (c >= d)
                    return Take(out_a);
                return Take(out_b);
            }
            if (e >= 0.0f)
                return Take(out_a);
            return Take(out_b);
        }
        if (both) {
            if (f >= e)
                return Take(out_b);
            return Take(out_a);
        }
        if (f >= 0.0f)
            return Take(out_b);
        return Take(out_a);
    }
    if (Near(v, 1.0f, 0.0001f)) {
        bool c_near = Near(c, 1.0f, 0.0001f);
        if (c_near && Near(d, 1.0f, 0.0001f)) {
            // Both run straight along the first axis: follow the path until an edge
            // turns away, at most once round.
            index = NextEdge(path, index);
            UnkSegment2D first = polygon_edges::EdgeAt(path, index);
            index = NextEdge(path, index);
            UnkSegment2D edge = polygon_edges::EdgeAt(path, index);
            CVector2D heading = Heading(self, edge);
            while (Near(heading.x, 1.0f, 0.000001f) &&
                   (first.start.x - g_unk_7101647774 > edge.start.x ||
                    first.start.x + g_unk_7101647774 < edge.start.x ||
                    first.start.y - g_unk_7101647774 > edge.start.y ||
                    first.start.y + g_unk_7101647774 < edge.start.y)) {
                index = NextEdge(path, index);
                UnkSegment2D next = polygon_edges::EdgeAt(path, index);
                fn_7100125b44(&edge, &next);
                heading = Heading(self, edge);
            }
            return Take(heading.y > 0.0f ? out_a : out_b);
        }
        if (Near(d, 1.0f, 0.0001f)) {
            if (e > 0.0f)
                return Take(out_a);
            return Take(out_b);
        }
        if (c_near) {
            if (f < 0.0f)
                return Take(out_a);
            return Take(out_b);
        }
        if (e < 0.0f)
            return Take(out_b);
        return Take(out_a);
    }
    if (c > v && d > v)
        return false;
    bool both = e >= 0.0f && f >= 0.0f;
    if (c <= v) {
        if (both) {
            if (f >= e)
                return Take(out_b);
            return Take(out_a);
        }
        if (e >= 0.0f)
            return Take(out_a);
        return Take(out_b);
    }
    if (both) {
        if (f >= e)
            return Take(out_b);
        return Take(out_a);
    }
    if (f >= 0.0f)
        return Take(out_b);
    return Take(out_a);
}
