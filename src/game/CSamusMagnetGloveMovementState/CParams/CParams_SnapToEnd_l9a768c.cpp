// CSamusMagnetGloveMovementState::CParams unit (tools/tu_map.py unit 1466): where Samus goes to hold a magnet surface
// from a point: the point on the segment, or the segment's nearer end when the point misses it or is on an end, moved
// off the surface by its kind (floor 0, wall 1, ceiling 2).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

inline CVector2D operator+(const UnkVec2Result& a, const CVector2D& b) {
    return CVector2D{a.x + b.x, a.y + b.y};
}

inline UnkVec2Result Below_l9a768c(const UnkVec2Result& a, const CVector2D& b) {
    return UnkVec2Result(a.x - b.x, a.y - b.y);
}

inline UnkVec2Result Above_l9a768c(const UnkVec2Result& a, const CVector2D& b) {
    return UnkVec2Result(a.x + b.x, a.y + b.y);
}

// The sweep handed to the probe, with its direction (UnkSweep2D's layout).
struct UnkMagnetSweep_l9a768c {
    UnkVec2Result start;
    UnkVec2Result end;
    UnkVec2Result delta;

    UnkMagnetSweep_l9a768c(const UnkVec2Result& s, const UnkVec2Result& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// The point moved along x onto the segment's end it is next to, if any.
inline UnkVec2Result SnapX_l9a768c(const UnkVec2Result& point, const UnkSegment2D* seg) {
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

struct UnkMagnetState_l9a64cc;

UnkVec2Result fn_71009a768c(UnkMagnetState_l9a64cc*, const CVector2D* point, const UnkSegment2D* edge,
                            const UnkSegment2D* seg, const s32* surface, bool* at_start, bool* at_end, bool* found) {
    const UnkVec2Result& from = *reinterpret_cast<const UnkVec2Result*>(point);
    UnkMagnetPoint_l9a768c position;
    position = CVector2D{0.0f, 0.0f};
    if (*surface == 0 || *surface == 1) {
        *found = fn_7100126018(seg, point, &position, 1.0f / fn_7100125fbc(seg));
    }
    if (*surface == 2) {
        // A ceiling: where the vertical line through the point meets the segment.
        const UnkVec2Result snapped = SnapX_l9a768c(from, seg);
        const UnkMagnetSweep_l9a768c sweep(Below_l9a768c(snapped, CVector2D{0.0f, 200.0f}),
                                           Above_l9a768c(snapped, CVector2D{0.0f, 200.0f}));
        UnkContact2D contact = {};
        *found = fn_710012bcd0(reinterpret_cast<const UnkSweep2D*>(&sweep), seg, &contact);
        if (*found)
            fn_710007b444(&position, reinterpret_cast<const UnkVec3*>(&contact.point));
    }

    if (!*found || NearPoint_l9a768c(seg->start, position) || NearPoint_l9a768c(seg->end, position)) {
        const f32 to_start = DistanceSq_l9a768c(from, seg->start);
        const f32 to_end = DistanceSq_l9a768c(from, seg->end);
        if (to_start <= to_end) {
            position = seg->start;
            *at_start = true;
            *at_end = false;
        } else {
            position = seg->end;
            *at_start = false;
            *at_end = true;
        }
    }

    const UnkVec2Result offset = Offset(*surface, edge);
    const CVector2D held = offset + position;
    return UnkVec2Result(held.x, held.y);
}
