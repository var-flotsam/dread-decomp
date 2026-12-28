// UnkTU2702 (CAIComponent's unit): the edge of a path at an index, with each end pulled in along the edge
// by the path's shift unless the neighbouring edge continues it too straightly.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkShiftedPath_l11632c {
    u8 pad_0x0[0x8];
    f32 limit;             // 0x8: the cosine above which a corner is left alone
    f32 shift;             // 0xc
    UnkPolygon2D polygon;  // 0x10
};

static inline u32 EdgeCount_l11632c(const UnkPolygon2D& p) {
    return p.count - (!p.closed & (p.count != 0));
}

// The edge from vertex i to the next one (the first after the last).
static inline UnkSegment2D EdgeAt_l11632c(const UnkPolygon2D& p, u32 i) {
    return UnkSegment2D(p.vertices[i].pos, (p.count - 1 == i ? p.vertices[0] : p.vertices[i + 1]).pos);
}

// The edge before edge i; for the first edge of an open path, a zero-length one at its start.
static inline UnkSegment2D PrevEdge_l11632c(const UnkPolygon2D& p, u32 i) {
    if ((i != 0) | (p.closed != 0))
        return EdgeAt_l11632c(p, (i != 0 ? i : EdgeCount_l11632c(p)) - 1);
    UnkSegment2D first = EdgeAt_l11632c(p, 0);
    return UnkSegment2D(first.start, first.start);
}

// The edge after edge i; for the last edge of an open path, a zero-length one at its end.
static inline UnkSegment2D NextEdge_l11632c(const UnkPolygon2D& p, u32 i) {
    if (!p.closed && EdgeCount_l11632c(p) - 1 <= i) {
        UnkSegment2D last = EdgeAt_l11632c(p, i);
        return UnkSegment2D(last.end, last.end);
    }
    return EdgeAt_l11632c(p, EdgeCount_l11632c(p) - 1 == i ? 0 : i + 1);
}

struct UnkDir_l11632c {
    f32 x;
    f32 y;
};

static inline UnkDir_l11632c Direction_l11632c(const UnkSegment2D& seg) {
    UnkDir_l11632c d;
    d.x = seg.end.x - seg.start.x;
    d.y = seg.end.y - seg.start.y;
    f32 length = sqrtf(d.x * d.x + d.y * d.y);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        d.x *= inv;
        d.y *= inv;
    }
    return d;
}

static inline f32 Dot_l11632c(const UnkDir_l11632c& a, const UnkDir_l11632c& b) {
    return a.x * b.x + a.y * b.y;
}

static inline UnkDir_l11632c Scaled_l11632c(const UnkDir_l11632c& d, f32 scale) {
    return {d.x * scale, d.y * scale};
}

// One end of the edge, as it is moved.
struct UnkEdgeEnd_l11632c {
    f32 x;
    f32 y;
    UnkEdgeEnd_l11632c(const CVector2D& p) : x(p.x), y(p.y) {}

    void CopyTo(CVector2D& p) const {
        p.x = x;
        p.y = y;
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710111632c(UnkShiftedPath_l11632c* self, const u32* index, UnkSegment2D* out) {
    u32 i = *index;
    {
        UnkSegment2D edge = EdgeAt_l11632c(self->polygon, i);
        fn_7100125b44(out, &edge);
    }
    if (!(self->shift > 0.0f))
        return;
    UnkSegment2D prev = PrevEdge_l11632c(self->polygon, i);
    UnkSegment2D next = NextEdge_l11632c(self->polygon, i);
    UnkDir_l11632c dir = Direction_l11632c(*out);
    UnkDir_l11632c prevDir = Direction_l11632c(prev);
    UnkDir_l11632c nextDir = Direction_l11632c(next);
    f32 limit = self->limit;
    UnkEdgeEnd_l11632c start(out->start);
    if (limit < 0.0f || Dot_l11632c(dir, prevDir) <= limit) {
        UnkDir_l11632c step = Scaled_l11632c(dir, self->shift);
        start.x = step.x + start.x;
        start.y = step.y + start.y;
    }
    UnkEdgeEnd_l11632c end(out->end);
    if (limit < 0.0f || Dot_l11632c(dir, nextDir) <= limit) {
        UnkDir_l11632c step = Scaled_l11632c(dir, self->shift);
        end.x = end.x - step.x;
        end.y = end.y - step.y;
    }
    start.CopyTo(out->start);
    end.CopyTo(out->end);
    out->field_0x10 = -1.0f;
}
