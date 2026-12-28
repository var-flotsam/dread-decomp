// Unit 108: whether the x range of any edge of a polygon comes within a tolerance of a value.
// A closed polygon has one edge per point (the last wraps to the first), an open one one fewer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygon108.h"
#include "game/UnkTU108.h"
#include "types.h"

static inline const base::math::CVector2D& Pt(const UnkPolyPoint108* p) {
    return *reinterpret_cast<const base::math::CVector2D*>(p);
}

// Typed as include/game/UnkTU108.h declares it.
bool fn_7100117aa8(UnkPolygon109* polygon, void* query, f32 tolerance) {
    UnkPolygon108* poly = reinterpret_cast<UnkPolygon108*>(polygon);
    const f32* value = static_cast<const f32*>(query);
    bool hit = false;
    for (u64 i = 0; !(hit | (i >= poly->EdgeCount())); ++i) {
        UnkPolyPoint108* start = poly->points + i;
        UnkPolyPoint108* end = start + 1;
        if (i == poly->count - 1)
            end = poly->points;
        UnkSegment2D seg(Pt(start), Pt(end));
        f32 hi = seg.start.x > seg.end.x ? seg.start.x : seg.end.x;
        f32 lo = seg.start.x < seg.end.x ? seg.start.x : seg.end.x;
        bool below = lo <= *value + tolerance;
        bool above = hi >= *value - tolerance;
        hit = above & below;
    }
    return hit;
}
