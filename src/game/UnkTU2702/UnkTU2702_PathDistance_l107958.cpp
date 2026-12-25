// Unit 2702 (hint CAIComponent): the distance along an AI component's path from one point to another,
// walking the segments forwards or backwards (FLT_MAX when an open path cannot be walked that way).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPath442.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPathVertex_l107958 {
    CVector2D pos;
    f32 field_0x8;
};

// The path the component follows (an UnkPath442).
struct UnkPath_l107958 {
    UnkPathVertex_l107958* vertices;
    u32 count;
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    u32 EdgeCount() const {
        u32 n = count;
        bool open = closed == 0;
        return n - ((n != 0) & open);
    }
    // The same for a path known to be open or closed.
    u32 EdgeCount(bool open) const { return count - (open & (count != 0)); }
    // The end of edge `i`: the next vertex, or the first one after the last.
    const CVector2D& EdgeEnd(u32 i) const { return count - 1 == i ? vertices[0].pos : vertices[i + 1].pos; }
    UnkSegment2D Edge(u32 i) const { return UnkSegment2D(vertices[i].pos, EdgeEnd(i)); }

    u32 Next(u32 i, bool open) const { return i == EdgeCount(open) - 1 ? 0 : i + 1; }
    u32 Prev(u32 i, bool open) const { return (i == 0 ? EdgeCount(open) : i) - 1; }
    u32 Next(u32 i) const { return i == EdgeCount() - 1 ? 0 : i + 1; }
    u32 Prev(u32 i) const { return (i == 0 ? EdgeCount() : i) - 1; }

    f32 Length(u32 i) const { return fn_710035e544(reinterpret_cast<const UnkPath442*>(this), i); }
};

struct UnkPathSelf_l107958 {
    u8 pad_0x0[0x68];
    UnkPath_l107958 path;  // 0x68
};

// A point copied word by word, as base::math::Vector3 is.
struct UnkPoint_l107958 : CVector2D {
    UnkPoint_l107958(const CVector2D& o) { Copy(o); }
    UnkPoint_l107958(const UnkPoint_l107958& o) { Copy(o); }
    UnkPoint_l107958& operator=(const CVector2D& o) {
        Copy(o);
        return *this;
    }

private:
    void Copy(const CVector2D& o) {
        reinterpret_cast<u32&>(x) = reinterpret_cast<const u32&>(o.x);
        reinterpret_cast<u32&>(y) = reinterpret_cast<const u32&>(o.y);
    }
};

static inline bool Near_l107958(f32 center, f32 v, f32 eps) {
    return center - eps <= v && center + eps >= v;
}

inline f32 Distance2D_l107958(const CVector2D& a, const CVector2D& b) {
    return base::math::Length(a - b);
}

struct UnkPathAI_l1074c0;

f32 fn_7101107958(UnkPathAI_l1074c0* ai, bool forward, const CVector2D* from, const CVector2D* to, s32 from_edge,
                  s32 to_edge, f32 from_t, f32 to_t) {
    UnkPathSelf_l107958* self = reinterpret_cast<UnkPathSelf_l107958*>(ai);
    if (from_edge == to_edge) {
        // Already there (within a thousandth).
        if (Near_l107958(from_t, to_t, 0.001f))
            return 0.0f;
        if (!self->path.closed) {
            if (forward ? from_t > to_t : from_t < to_t)
                return FLT_MAX;
            return Distance2D_l107958(*to, *from);
        }
        UnkSegment2D seg = self->path.Edge(from_edge);
        CVector2D dir = seg.end - seg.start;
        CVector2D d = *to - *from;
        CVector2D step = {forward ? d.x : -d.x, forward ? d.y : -d.y};
        if (base::math::Dot(dir, step) > 0)
            return base::math::Length(d);
        // Behind on the same edge: once round the whole loop.
        f32 total = 0.0f;
        for (u32 i = 0; i < self->path.EdgeCount(); i++)
            total += self->path.Length(i);
        return total;
    }

    bool open = !self->path.closed;
    if (open && (forward ? from_edge > to_edge : from_edge < to_edge))
        return FLT_MAX;

    u32 last = to_edge;
    u32 i = forward ? self->path.Next(from_edge, open) : self->path.Prev(from_edge, open);
    UnkSegment2D seg = self->path.Edge(i);
    // Where the walk enters the edge.
    const CVector2D& entry = forward ? seg.start : seg.end;
    UnkPoint_l107958 corner = entry;
    f32 total = 0.0f;
    total += Distance2D_l107958(corner, *from);
    if (i != last) {
        total += self->path.Length(i);
        if (forward) {
            for (;;) {
                i = self->path.Next(i);
                UnkSegment2D next = self->path.Edge(i);
                fn_7100125b44(&seg, &next);
                if (i == last)
                    break;
                total += self->path.Length(i);
            }
            corner = entry;
        } else {
            for (;;) {
                i = self->path.Prev(i);
                UnkSegment2D next = self->path.Edge(i);
                fn_7100125b44(&seg, &next);
                if (i == last)
                    break;
                total += self->path.Length(i);
            }
            corner = entry;
        }
    }
    total += Distance2D_l107958(*to, corner);
    return total;
}
