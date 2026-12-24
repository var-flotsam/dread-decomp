// CSamusMagnetGloveMovementState::CParams unit (tools/tu_map.py unit 1466): where Samus goes to hold a magnet surface
// from a point: the point on the segment, or the segment's nearer end when the point misses it or is on an end, moved
// off the surface by its kind (floor 0, wall 1, ceiling 2). Names and layouts are placeholders.
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU110.h"
#include "game/UnkTU55.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

static inline bool Near(f32 value, f32 target) {
    return value - 0.01f <= target && value + 0.01f >= target;
}

// A point assigned component by component.
struct UnkMagnetPoint_l9a768c : CVector2D {
    UnkMagnetPoint_l9a768c(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    UnkMagnetPoint_l9a768c& operator=(const CVector2D& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

inline bool NearPoint_l9a768c(const CVector2D& a, const CVector2D& b) {
    return Near(a.x, b.x) && Near(a.y, b.y);
}

inline f32 DistanceSq_l9a768c(const UnkVec2Result& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

// One end of the segment, and which one it is.
inline void TakeEnd_l9a768c(UnkMagnetPoint_l9a768c* out, const UnkSegment2D* seg, bool start, bool* at_start,
                            bool* at_end) {
    if (start) {
        *out = seg->start;
        *at_start = true;
        *at_end = false;
    } else {
        *out = seg->end;
        *at_start = false;
        *at_end = true;
    }
}

static inline CVector2D operator+(const UnkVec2Result& a, const CVector2D& b) {
    return CVector2D{a.x + b.x, a.y + b.y};
}

static inline CVector2D operator-(const UnkVec2Result& a, const CVector2D& b) {
    return CVector2D{a.x - b.x, a.y - b.y};
}

// The point moved along x onto the segment's end it is next to, if any.
static inline UnkVec2Result SnapX(const UnkVec2Result& point, const UnkSegment2D* seg) {
    UnkVec2Result snapped(point);
    if (Near(snapped.x, seg->start.x))
        snapped.x = seg->start.x;
    else if (Near(snapped.x, seg->end.x))
        snapped.x = seg->end.x;
    return snapped;
}

// How far off the surface Samus holds on.
static inline UnkVec2Result Offset(s32 surface, const UnkSegment2D* seg) {
    switch (surface) {
    case 0: {
        const UnkVec2Result normal = fn_7100125e78(seg);
        return UnkVec2Result(normal.x * 42.0f, normal.y * -13.5f);
    }
    case 1: {
        const UnkVec2Result normal = fn_7100125e78(seg);
        return UnkVec2Result(normal.x * 0.0f, normal.y * 100.0f);
    }
    case 2:
        return UnkVec2Result(0.0f, -100.0f);
    }
    return UnkVec2Result(0.0f, 0.0f);
}

UnkVec2Result fn_71009a768c(UnkNoArg, const UnkVec2Result* point, const UnkSegment2D* edge, const UnkSegment2D* seg,
                            const s32* surface, bool* at_start, bool* at_end, bool* found) {
    UnkMagnetPoint_l9a768c position(0.0f, 0.0f);
    if (*surface == 0 || *surface == 1) {
        *found = fn_7100126018(seg, reinterpret_cast<const CVector2D*>(point), &position, 1.0f / fn_7100125fbc(seg));
    }
    if (*surface == 2) {
        // A ceiling: where the vertical line through the point meets the segment.
        const UnkVec2Result snapped = SnapX(*point, seg);
        UnkSweep2D sweep;
        sweep.start = snapped - CVector2D{0.0f, 200.0f};
        sweep.end = snapped + CVector2D{0.0f, 200.0f};
        sweep.delta = CVector2D{sweep.end.x - sweep.start.x, sweep.end.y - sweep.start.y};
        UnkContact2D contact = {};
        *found = fn_710012bcd0(&sweep, seg, &contact);
        if (*found)
            fn_710007b444(&position, reinterpret_cast<const UnkVec3*>(&contact.point));
    }

    if (!*found || NearPoint_l9a768c(seg->start, position) || NearPoint_l9a768c(seg->end, position)) {
        bool nearer_start = DistanceSq_l9a768c(*point, seg->start) <= DistanceSq_l9a768c(*point, seg->end);
        TakeEnd_l9a768c(&position, seg, nearer_start, at_start, at_end);
    }

    const UnkVec2Result offset = Offset(*surface, edge);
    const CVector2D held = offset + position;
    return UnkVec2Result(held.x, held.y);
}
