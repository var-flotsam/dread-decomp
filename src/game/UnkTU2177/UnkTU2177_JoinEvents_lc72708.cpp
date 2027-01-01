// build-flags: debug-info
// Unit 2177: joins the recorded events (corners at an angle around a centre) into one path, from a cursor that
// follows the outlines' edges, jumps to the next event or casts away from the centre until every event is used.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2177.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkVec2_lc72708 {
    UnkVec2_lc72708() {}
    UnkVec2_lc72708(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_lc72708(const UnkVec2_lc72708& o) : x(o.x), y(o.y) {}
    UnkVec2_lc72708& operator=(const UnkVec2_lc72708& o) {
        x = o.x;
        y = o.y;
        return *this;
    }

    f32 x;
    f32 y;
};

inline bool IsApart(f32 a, f32 b, f32 tolerance) {
    return a - tolerance > b || a + tolerance < b;
}

inline bool operator!=(const UnkVec2_lc72708& a, const UnkVec2_lc72708& b) {
    return IsApart(a.x, b.x, g_unk_7101647774) || IsApart(a.y, b.y, g_unk_7101647774);
}

inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

inline bool IsNear(const UnkVec2_lc72708& a, const UnkVec2_lc72708& b, f32 tolerance) {
    return IsNear(a.x, b.x, tolerance) && IsNear(a.y, b.y, tolerance);
}

inline UnkVec2_lc72708 ToVec2(const base::math::CVector3D& v) {
    UnkVec2_lc72708 out;
    fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&out), &v);
    return out;
}

// A segment without the last word of UnkSegment2D: the stack slots here have room for 0x14 bytes only.
struct UnkEdge_lc72708 {
    UnkEdge_lc72708() : start(0.0f, 0.0f), end(0.0f, 0.0f), length(-1.0f) {}
    UnkEdge_lc72708(const UnkVec2_lc72708& s, const UnkVec2_lc72708& e) {
        new (this) UnkSegment2D(reinterpret_cast<const CVector2D&>(s), reinterpret_cast<const CVector2D&>(e));
    }
    UnkEdge_lc72708(const UnkEdge_lc72708& o) : start(o.start), end(o.end), length(-1.0f) {}

    UnkEdge_lc72708& operator=(const UnkEdge_lc72708& o) {
        fn_7100125b44(reinterpret_cast<UnkSegment2D*>(this), reinterpret_cast<const UnkSegment2D*>(&o));
        return *this;
    }
    UnkEdge_lc72708& operator=(const UnkSegment2D& o) {
        fn_7100125b44(reinterpret_cast<UnkSegment2D*>(this), &o);
        return *this;
    }

    const UnkSegment2D* Segment() const { return reinterpret_cast<const UnkSegment2D*>(this); }
    UnkVec2Result Normal() const { return fn_7100125e78(Segment()); }
    // Whether the point lies on the segment or just past either end.
    bool Touches(const UnkVec2_lc72708& p) const {
        return fn_7100125c64(Segment(), reinterpret_cast<const base::math::CVector2D*>(&p), true, 0.001f);
    }

    UnkVec2_lc72708 start;
    UnkVec2_lc72708 end;
    f32 length;  // negative until it is computed
};
static_assert(sizeof(UnkEdge_lc72708) == 0x14, "UnkEdge_lc72708 layout");

struct UnkVertex_lc72708 {
    UnkVec2_lc72708 pos;
    f32 field_0x8;
};

// An outline in the world's pool: a run of vertices, closed or open.
struct UnkOutline_lc72708 {
    UnkVertex_lc72708* vertices;
    u32 count;
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    u32 EdgeCount() const { return count - ((closed == 0) & (count != 0)); }
    u32 LastEdge() const { return EdgeCount() - 1; }
    u32 NextEdge(u32 i) const { return LastEdge() == i ? 0 : i + 1; }
    const UnkVec2_lc72708& EdgeEnd(u32 i) const { return count - 1 == i ? vertices[0].pos : vertices[i + 1].pos; }
    UnkEdge_lc72708 Edge(u32 i) const { return UnkEdge_lc72708(vertices[i].pos, EdgeEnd(i)); }
    UnkSegment2D Segment(u32 i) const {
        return UnkSegment2D(reinterpret_cast<const CVector2D&>(vertices[i].pos),
                            reinterpret_cast<const CVector2D&>(EdgeEnd(i)));
    }
};

// The edge after edge `i`, or the empty one at its end when the outline stops there.
inline UnkEdge_lc72708 EdgeAfter(const UnkOutline_lc72708* outline, u32 i) {
    if (outline->closed || outline->LastEdge() > i)
        return outline->Edge(outline->NextEdge(i));
    UnkEdge_lc72708 edge = outline->Edge(i);
    return UnkEdge_lc72708(edge.end, edge.end);
}

struct UnkPlace_lc72708 {
    UnkPlace_lc72708() : pos(0.0f, 0.0f), side(0), angle(0.0f), outline(nullptr), edge(0) {}
    UnkPlace_lc72708(const UnkVec2_lc72708& p, u32 s, f32 a, const UnkOutline_lc72708* o, u32 e)
        : pos(p), side(s), angle(a), outline(o), edge(e) {}
    bool HasNextEdge() const { return edge < outline->LastEdge(); }

    UnkVec2_lc72708 pos;
    u32 side;
    f32 angle;
    const UnkOutline_lc72708* outline;  // 0x10
    u32 edge;                           // 0x18
};

struct UnkRecord_lc72708 : UnkPlace_lc72708 {
    UnkRecord_lc72708() : field_0x1c(0.0f, 0.0f), used(false), valid(false) {}
    UnkRecord_lc72708(const UnkVec2_lc72708& p, u32 s, f32 a, const UnkOutline_lc72708* o, u32 e, u8 is_used = 0,
                      u8 is_valid = 1)
        : UnkPlace_lc72708(p, s, a, o, e), field_0x1c(0.0f, 0.0f), used(is_used), valid(is_valid) {}

    // Goes to a place on the outline it is on.
    void MoveTo(const UnkVec2_lc72708& p, u32 s, f32 a, u32 e) {
        pos = p;
        side = s;
        angle = a;
        edge = e;
        field_0x1c = UnkVec2_lc72708(0.0f, 0.0f);
    }

    UnkVec2_lc72708 field_0x1c;
    u8 used;  // 0x24
    u8 valid;
};
static_assert(sizeof(UnkRecord_lc72708) == 0x28, "UnkRecord_lc72708 layout");

inline bool operator==(const UnkRecord_lc72708& a, const UnkRecord_lc72708& b) {
    return IsNear(a.pos, b.pos, 1.0f) && a.angle == b.angle && a.outline == b.outline;
}

// An in-place array: the values follow the count, at a multiple of four.
template <class T, u32 N>
struct UnkInPlaceArray_lc72708 {
    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
    T& Back() { return begin()[count - 1]; }

    bool Contains(const T& value) {
        T* it = begin();
        T* last = end();
        while (it != last && !(*it == value))
            ++it;
        return it != end();
    }
    void AddUnique(T value) {
        if (!Contains(value)) {
            new (&begin()[count]) T(value);
            ++count;
        }
    }

    // The value at `i`; the array grows to hold it.
    T& At(u32 i) {
        u32 size = i + 1;
        if (size > count) {
            for (u64 j = count; j < size; ++j)
                new (&begin()[j]) T();
            count = size;
        }
        return begin()[i];
    }

    u32 count;
    alignas(4) u8 storage[N * sizeof(T)];
};

struct UnkEvents_lc72708 : UnkInPlaceArray_lc72708<UnkRecord_lc72708, 300> {
    bool HasUnused() {
        for (const UnkRecord_lc72708& event : *this) {
            if (!event.used)
                return true;
        }
        return false;
    }
    // A copy of the first event not used yet, or an empty record.
    UnkRecord_lc72708 FirstUnused() {
        for (UnkRecord_lc72708 event : *this) {
            if (!event.used)
                return event;
        }
        return UnkRecord_lc72708();
    }
    void MarkFirstUnused() {
        for (UnkRecord_lc72708& event : *this) {
            if (!event.used) {
                event.used = true;
                break;
            }
        }
    }
    UnkRecord_lc72708 TakeFirstUnused() {
        for (UnkRecord_lc72708& event : *this) {
            if (!event.used) {
                event.used = true;
                return event;
            }
        }
        return UnkRecord_lc72708();
    }
};

inline f32 RoundToInteger(f32 v) {
    return v >= 0.0f ? floorf(v + 0.5f) : ceilf(v - 0.5f);
}

// A cosine to three places, or to six near the ends of its range, where it changes slowly.
inline f32 RoundCosine(f32 v) {
    if (v > 0.97f || v < -0.97f)
        v = RoundToInteger(v * 1000000.0f) * 0.000001f;
    else
        v = RoundToInteger(v * 1000.0f) * 0.001f;
    return v;
}

// The same with four places.
inline f32 RoundCosineFine(f32 v) {
    if (v > 0.97f || v < -0.97f)
        v = RoundToInteger(v * 1000000.0f) * 0.000001f;
    else
        v = RoundToInteger(v * 10000.0f) * 0.0001f;
    return v;
}

inline f32 Dot(const UnkVec2_lc72708& a, const UnkVec2Result& b) {
    return a.x * b.x + a.y * b.y;
}

struct UnkScan_lc72708 {
    u8 pad_0x0[0xd8];
    u8 pool[8];  // 0xd8
    u8 pad_0xe0[0x70];
    UnkVec2_lc72708 center;                                // 0x150
    UnkVec2_lc72708 direction;                             // 0x158
    u8 pad_0x160[0x8];
    u32 mask;                                              // 0x168
    f32 reach;                                             // 0x16c
    UnkTree* tree;                                         // 0x170
    UnkEvents_lc72708 events;                              // 0x178
    UnkInPlaceArray_lc72708<UnkRecord_lc72708, 300> path;  // 0x305c
    const UnkOutline_lc72708* target;                      // 0x5f40
    s32 max_steps;                                         // 0x5f48

    // The unit vector from the centre to a point.
    UnkVec2_lc72708 DirectionTo(const UnkVec2_lc72708& p) const {
        UnkVec2_lc72708 d(p.x - center.x, p.y - center.y);
        f32 length = sqrtf(d.x * d.x + d.y * d.y);
        if (length != 0.0f) {
            d.x /= length;
            d.y /= length;
        }
        return d;
    }
    f32 CosineOf(const UnkVec2_lc72708& d) const { return d.x * direction.x + d.y * direction.y; }
    f32 FineAngleTo(const UnkVec2_lc72708& p) const { return RoundCosineFine(CosineOf(DirectionTo(p))); }
    f32 SquaredDistanceTo(const UnkVec2_lc72708& p) const {
        return (p.x - center.x) * (p.x - center.x) + (p.y - center.y) * (p.y - center.y);
    }
    const UnkOutline_lc72708* Bounds() {
        return reinterpret_cast<const UnkOutline_lc72708*>(
            ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(pool), 0));
    }
};
static_assert(__builtin_offsetof(UnkScan_lc72708, events) == 0x178, "UnkScan_lc72708 layout");
static_assert(__builtin_offsetof(UnkScan_lc72708, path) == 0x305c, "UnkScan_lc72708 layout");
static_assert(__builtin_offsetof(UnkScan_lc72708, max_steps) == 0x5f48, "UnkScan_lc72708 layout");

// Where two segments cross, as fn_710012be70 fills it in.
struct UnkCrossing_lc72708 {
    base::math::CVector3D point;
    base::math::CVector3D normal_a;
    base::math::CVector3D normal_b;
    u32 field_0x24;
    u32 flags;
};

inline bool FindCrossing(const UnkEdge_lc72708& a, const UnkEdge_lc72708& b, UnkCrossing_lc72708* out) {
    return fn_710012be70(a.Segment(), b.Segment(), reinterpret_cast<UnkContact_710012be70*>(out), 1.0f, false);
}

struct UnkPathCopy_b0255;
inline bool IsInside(const UnkOutline_lc72708* outline, const UnkOutline_lc72708* other) {
    return fn_7100118ef0(reinterpret_cast<UnkPathCopy_b0255*>(const_cast<UnkOutline_lc72708*>(outline)),
                         const_cast<UnkOutline_lc72708*>(other));
}

inline f32 SquaredDistance(const UnkVec2_lc72708& center, const UnkVec2_lc72708& p) {
    return (p.x - center.x) * (p.x - center.x) + (p.y - center.y) * (p.y - center.y);
}

inline UnkVec2_lc72708 Direction(const UnkVec2_lc72708& center, const UnkVec2_lc72708& p) {
    UnkVec2_lc72708 d(p.x - center.x, p.y - center.y);
    f32 length = sqrtf(d.x * d.x + d.y * d.y);
    if (length != 0.0f) {
        d.x /= length;
        d.y /= length;
    }
    return d;
}

// fn_7100c74e4c and fn_7100c75684 with the types of this file. The first gives the place reached from `from` along its
// ray from the centre; `taken` is set when that is the next event's.
typedef UnkRecord_lc72708 (*UnkCast_lc72708)(UnkScan_lc72708* self, UnkVec2_lc72708 from,
                                             const UnkOutline_lc72708* outline, bool outward, bool* taken);
typedef void (*UnkWalk_lc72708)(UnkScan_lc72708* self, UnkRecord_lc72708* place, const UnkRecord_lc72708* next,
                                const UnkEdge_lc72708* edge, UnkVec2_lc72708 end, f32 distance, f32 next_distance);

bool fn_7100c72708(UnkScan_lc72708* self, UnkRecord_lc72708 cursor) {
    UnkEvents_lc72708& events = self->events;
    auto& path = self->path;
    s32 steps = 0;
    while (events.HasUnused()) {
        if (steps > self->max_steps)
            return false;
        ++steps;

        if (!path.Contains(cursor))
            path.AddUnique(cursor);

        UnkRecord_lc72708 next = events.FirstUnused();
        if (IsNear(cursor.pos, next.pos, 0.1f) && cursor.angle == next.angle) {
            if (cursor.outline == next.outline) {
                events.MarkFirstUnused();
                next = events.FirstUnused();
            } else {
                cursor = events.TakeFirstUnused();
                continue;
            }
        }

        const UnkRecord_lc72708& last = events.Back();
        if (!IsNear(cursor.pos, last.pos, 0.1f) && cursor.angle == last.angle) {
            if (!path.Contains(last))
                path.AddUnique(last);
            break;
        }

        // The edge the cursor is on, or the one after it when the cursor stands at its end.
        u32 edge = cursor.edge;
        UnkEdge_lc72708 segment;
        if (cursor.outline) {
            if (edge == cursor.outline->EdgeCount())
                segment = cursor.outline->Segment(edge - 1);
            else
                segment = cursor.outline->Segment(edge);
        }
        if (IsNear(cursor.pos, segment.end, 0.1f)) {
            const UnkOutline_lc72708* outline = cursor.outline;
            if (outline->closed && cursor.edge == outline->LastEdge()) {
                segment = outline->Edge(outline->NextEdge(cursor.edge));
            } else if (!outline->closed && cursor.edge == outline->EdgeCount()) {
                segment = outline->Edge(0);
                if (!segment.Touches(next.pos) && next.angle != events.At(0).angle) {
                    bool taken = false;
                    UnkRecord_lc72708 place = reinterpret_cast<UnkCast_lc72708>(&fn_7100c74e4c)(self, next.pos, next.outline, true, &taken);
                    if (place.valid) {
                        if (!path.Contains(place))
                            path.AddUnique(place);
                    }
                }
                events.MarkFirstUnused();
                cursor = next;
                continue;
            } else {
                UnkEdge_lc72708 after = EdgeAfter(outline, cursor.edge);
                if (after.start != after.end)
                    segment = after;
            }
            if (cursor.HasNextEdge())
                edge = cursor.edge + 1;
            else
                edge = 0;
        }

        UnkVec2_lc72708 end(segment.end);
        UnkVec2_lc72708 to_end = Direction(self->center, end);
        f32 facing = RoundCosine(Dot(to_end, segment.Normal()));
        f32 angle = RoundCosine(self->CosineOf(to_end));

        bool level = IsNear(facing, 0.0f, 0.01f);
        if (facing < 0.0f || level) {
            if (angle == next.angle) {
                f32 end_distance = SquaredDistance(self->center, end);
                f32 next_distance = SquaredDistance(self->center, next.pos);
                if (end_distance > next_distance) {
                    if (!segment.Touches(next.pos) && next.angle != events.At(0).angle) {
                        bool taken = false;
                        UnkRecord_lc72708 place = reinterpret_cast<UnkCast_lc72708>(&fn_7100c74e4c)(self, next.pos, next.outline, true, &taken);
                        if (place.valid) {
                            if (!path.Contains(place))
                                path.AddUnique(place);
                            if (taken) {
                                events.MarkFirstUnused();
                                cursor = place;
                                continue;
                            }
                        }
                    }
                    events.MarkFirstUnused();
                    cursor = next;
                    continue;
                }
                if (IsNear(end, next.pos, 0.1f)) {
                    events.MarkFirstUnused();
                    cursor = next;
                    continue;
                }
                if (cursor.outline == self->target) {
                    events.MarkFirstUnused();
                    cursor = next;
                    continue;
                }
                // Passes the events at this angle that are no nearer than the edge's end.
                while (next_distance > end_distance || IsNear(end_distance, next_distance, 0.001f)) {
                    if (!events.HasUnused() || !next.valid)
                        return true;
                    events.MarkFirstUnused();
                    next = events.FirstUnused();
                    if (!next.valid)
                        return true;
                    next_distance = SquaredDistance(self->center, next.pos);
                    if (angle != next.angle)
                        break;
                }
                const UnkOutline_lc72708* outline = cursor.outline;
                u32 on_edge = cursor.edge;
                u32 side = IsInside(self->Bounds(), outline);
                cursor = UnkRecord_lc72708(end, side, angle, outline, on_edge);
                continue;
            }
            if (angle > next.angle) {
                // The edge's end lies past the next event: finds which of the two is nearer along the event's ray.
                UnkEdge_lc72708 ray(self->center, next.pos);
                UnkCrossing_lc72708 crossing = {};
                bool crosses = FindCrossing(ray, segment, &crossing);
                f32 next_distance = SquaredDistance(self->center, next.pos);
                f32 distance;
                if (crosses) {
                    distance = SquaredDistance(self->center, ToVec2(crossing.point));
                    if (IsNear(next.pos, ToVec2(crossing.point), 0.1f)) {
                        if (IsNear(cursor.pos, next.pos, 5.0f)) {
                            if (IsInside(next.outline, self->target))
                                events.MarkFirstUnused();
                            else
                                cursor = events.FirstUnused();
                        } else {
                            cursor = events.TakeFirstUnused();
                        }
                        continue;
                    }
                } else {
                    distance = SquaredDistance(self->center, end);
                }
                if (distance > next_distance) {
                    UnkRecord_lc72708 place(next);
                    reinterpret_cast<UnkWalk_lc72708>(&fn_7100c75684)(self, &place, &next, &segment, end, distance, next_distance);
                    cursor = place;
                    continue;
                }
                bool arrived = false;
                while (distance < next_distance && angle > next.angle) {
                    events.MarkFirstUnused();
                    next = events.FirstUnused();
                    if (IsNear(next.pos, end, 0.1f)) {
                        arrived = true;
                        break;
                    }
                    ray = UnkEdge_lc72708(self->center, next.pos);
                    if (FindCrossing(ray, segment, &crossing))
                        distance = SquaredDistance(self->center, ToVec2(crossing.point));
                    else
                        distance = SquaredDistance(self->center, end);
                    next_distance = SquaredDistance(self->center, next.pos);
                    if (IsNear(distance, next_distance, 1.0f))
                        break;
                }
                if (arrived) {
                    events.MarkFirstUnused();
                    cursor = next;
                    continue;
                }
                if (next.angle <= angle) {
                    UnkRecord_lc72708 place(next);
                    reinterpret_cast<UnkWalk_lc72708>(&fn_7100c75684)(self, &place, &next, &segment, end, distance, next_distance);
                    cursor = place;
                } else {
                    cursor.MoveTo(end, next.side, angle, edge);
                }
                continue;
            }
            u32 side = next.side;
            const UnkOutline_lc72708* outline = cursor.outline;
            u8 used = cursor.used;
            u8 valid = cursor.valid;
            if (!IsInside(self->Bounds(), next.outline) && IsInside(self->Bounds(), outline))
                side = 1;
            if (valid) {
                if (!IsNear(cursor.pos, end, 0.1f)) {
                    cursor = UnkRecord_lc72708(end, side, angle, outline, edge, used, valid);
                } else {
                    cursor = events.TakeFirstUnused();
                    if (!segment.Touches(cursor.pos)) {
                        bool taken = false;
                        UnkRecord_lc72708 place = reinterpret_cast<UnkCast_lc72708>(&fn_7100c74e4c)(self, cursor.pos, cursor.outline, true, &taken);
                        if (place.valid) {
                            if (!path.Contains(place))
                                path.AddUnique(place);
                        }
                    }
                }
                continue;
            }
            if (!IsInside(outline, next.outline)) {
                path.Back().side = 1;
                bool taken = false;
                UnkRecord_lc72708 place = reinterpret_cast<UnkCast_lc72708>(&fn_7100c74e4c)(self, next.pos, next.outline, false, &taken);
                if (place.valid) {
                    if (!path.Contains(place))
                        path.AddUnique(place);
                }
            }
        } else {
            // The edge turns away from the centre: casts outward from the cursor.
            bool taken = false;
            UnkRecord_lc72708 place = reinterpret_cast<UnkCast_lc72708>(&fn_7100c74e4c)(self, cursor.pos, cursor.outline, true, &taken);
            if (!(IsNear(place.pos, cursor.pos, 0.1f) && cursor.outline == place.outline)) {
                if (place.valid) {
                    if (IsNear(place.pos, next.pos, 5.0f)) {
                        cursor = events.TakeFirstUnused();
                        continue;
                    }
                    while (next.angle < place.angle && events.HasUnused()) {
                        events.MarkFirstUnused();
                        next = events.FirstUnused();
                    }
                    while (next.angle == place.angle && events.HasUnused() &&
                           self->FineAngleTo(next.pos) < self->FineAngleTo(place.pos)) {
                        events.MarkFirstUnused();
                        next = events.FirstUnused();
                    }
                    cursor = place;
                    continue;
                }
                if (taken) {
                    cursor = place;
                    continue;
                }
                if (!IsInside(cursor.outline, next.outline)) {
                    path.Back().side = 1;
                    taken = false;
                    UnkRecord_lc72708 beyond = reinterpret_cast<UnkCast_lc72708>(&fn_7100c74e4c)(self, next.pos, next.outline, true, &taken);
                    if (beyond.valid) {
                        if (!path.Contains(beyond))
                            path.AddUnique(beyond);
                    }
                    if (taken) {
                        events.MarkFirstUnused();
                        cursor = beyond;
                        continue;
                    }
                }
            }
        }
        // Nothing leads on from the cursor: goes to the next event.
        cursor = events.TakeFirstUnused();
    }
    return true;
}

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164b9b0[];
// The vtable of a hit query that knows the outline the ray starts from.
extern void* g_unk_7101aa4fd0[];

// What a hit lies in; kind 0x10 holds a pool of outlines.
struct UnkWorld_lc74e4c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();  // its kind
    UnkPool_0x48* Outlines() { return reinterpret_cast<UnkPool_0x48*>(outlines); }

    u8 pad_0x8[0xa0];
    u8 outlines[8];  // 0xa8
};

struct UnkWorldOwner_lc74e4c {
    u8 pad_0x0[0x158];
    UnkWorld_lc74e4c* world;  // 0x158
};

struct UnkHitObject_lc74e4c : base::RefCounted {
    UnkWorldOwner_lc74e4c* owner;  // 0x10
};

struct UnkHitRef_lc74e4c {
    UnkHitObject_lc74e4c* ptr;

    UnkHitRef_lc74e4c() : ptr(nullptr) {}
    UnkHitRef_lc74e4c(const UnkHitRef_lc74e4c& o) : ptr(o.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkHitRef_lc74e4c() {
        if (UnkHitObject_lc74e4c* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_lc74e4c : CVector3D {
    UnkHitVec_lc74e4c() : CVector3D{0.0f, 0.0f, 0.0f} {}
};

struct UnkHit_lc74e4c {
    UnkHitRef_lc74e4c object;
    UnkHitRef_lc74e4c field_0x8;
    u32 handle;
    UnkHitVec_lc74e4c point;       // 0x14
    UnkHitVec_lc74e4c field_0x20;
    UnkHitVec_lc74e4c normal;      // 0x2c
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_lc74e4c() : handle(-1), field_0x38(0), flags(0), field_0x40(0) {}
};

// Where the ray starts and the outline it starts from, which the query leaves out.
struct UnkRayStart_lc74e4c {
    CVector3D pos;
    void* owner;

    void Set(CVector2D p, void* new_owner) {
        pos.x = p.x;
        pos.y = p.y;
        pos.z = 0.0f;
        owner = new_owner;
    }
};

// What the tree's queries fill in: the hit.
struct UnkHitQuery_lc74e4c {
    void** vtable;
    UnkHit_lc74e4c hit;

    UnkHitQuery_lc74e4c() {}
    ~UnkHitQuery_lc74e4c() { vtable = g_unk_7101a20ed8 + 2; }
};

// The nearest hit from a start.
struct UnkQuery_lc74e4c : UnkHitQuery_lc74e4c {
    bool field_0x50;
    UnkRayStart_lc74e4c start;  // 0x58

    UnkQuery_lc74e4c(CVector2D pos, void* owner) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        start.Set(pos, owner);
    }
};
static_assert(__builtin_offsetof(UnkQuery_lc74e4c, start) == 0x58, "UnkQuery_lc74e4c layout");

// The same, leaving out hits by the start as well.
struct UnkTouchQuery_lc74e4c : UnkQuery_lc74e4c {
    bool field_0x70;
    UnkRayStart_lc74e4c touch;  // 0x78

    UnkTouchQuery_lc74e4c(CVector2D pos, void* owner) : UnkQuery_lc74e4c(pos, owner) {
        vtable = g_unk_7101aa4fd0 + 2;
        field_0x70 = false;
        touch.Set(pos, owner);
    }
};
static_assert(sizeof(UnkTouchQuery_lc74e4c) == 0x90, "UnkTouchQuery_lc74e4c layout");

static inline CVector2D Add(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x + b.x, a.y + b.y};
}

static inline CVector2D Sub(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x - b.x, a.y - b.y};
}

static inline CVector2D Scale(const CVector2D& v, f32 s) {
    return CVector2D{v.x * s, v.y * s};
}

static inline f32 Length(const CVector2D& v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

// Scales the vector to unit length; a zero vector stays as it is.
static inline void Normalize(CVector2D& v) {
    const f32 length = Length(v);
    if (length != 0.0f) {
        v.x /= length;
        v.y /= length;
    }
}

// The 3D vector's x and y.
static inline CVector2D Flat(const CVector3D& v) {
    CVector2D flat;
    fn_710007b430(&flat, &v);
    return flat;
}

// A segment with its extent, as the tree's query takes it.
struct UnkCast_lc74e4c {
    CVector2D from;
    CVector2D to;
    CVector2D delta;

    UnkCast_lc74e4c(const CVector2D& a, const CVector2D& b) : from(a), to(b), delta(Sub(b, a)) {}
};

// The whole number nearest to x, halves away from zero.
static inline f32 Round(f32 x) {
    return x >= 0.0f ? floorf(x + 0.5f) : ceilf(x - 0.5f);
}

// x * scale rounded to a whole number, times `step`.
static inline f32 RoundTo(f32 x, f32 scale, f32 step) {
    return Round(x * scale) * step;
}

// x rounded to a millionth near +-1, to a thousandth elsewhere.
static inline f32 Quantize(f32 x) {
    if (x > 0.97f || x < -0.97f)
        x = RoundTo(x, 1000000.0f, 0.000001f);
    else
        x = RoundTo(x, 1000.0f, 0.001f);
    return x;
}

// Places the node at a point of an outline; its layer is the cosine of its angle from the search's direction.
static inline const UnkNode_lc75684& Place(UnkNode_lc75684& node, const UnkNodeSearch_lc75684* self, CVector2D pos,
                                           void* outline, u32 index) {
    CVector2D d;
    d.x = pos.x - self->origin.x;
    d.y = pos.y - self->origin.y;
    Normalize(d);
    node.layer = Quantize(d.x * self->direction.x + d.y * self->direction.y);
    node.pos.x = pos.x;
    node.pos.y = pos.y;
    node.owner = outline;
    node.field_0x18 = index;
    node.field_0x25 = true;
    return node;
}

UnkNode_lc75684 fn_7100c74e4c(UnkNodeSearch_lc75684* self, UnkNodePoint_lc75684 pos, void* owner, bool flag,
                              bool* found) {
    const f32 to_x = self->origin.x - pos.x;
    const f32 to_y = self->origin.y - pos.y;
    const f32 distance = sqrtf(to_x * to_x + to_y * to_y);
    CVector2D dir;
    dir.x = pos.x - self->origin.x;
    dir.y = pos.y - self->origin.y;
    const f32 reach = self->reach;
    Normalize(dir);

    const CVector2D margin = Scale(dir, 5.0f);
    const UnkCast_lc74e4c around(Sub(pos, margin), Add(margin, pos));
    UnkTouchQuery_lc74e4c touched(pos, owner);
    if (fn_7100d5c518(self->tree, self->mask, reinterpret_cast<const UnkBox*>(&around), &touched, 2) && flag) {
        const UnkHitRef_lc74e4c object = touched.hit.object;
        const UnkHitRef_lc74e4c other = touched.hit.field_0x8;
        const u32 handle = touched.hit.handle;
        UnkWorld_lc74e4c* world = object.ptr->owner->world;
        if ((world != nullptr) & (world->vf_0x18() == 0x10)) {
            UnkStruct_0x48* outline = ResolveHandleToPoolSlot(world->Outlines(), handle);
            const u32 index = handle & 0xffff;
            if (!fn_7100118ef0(reinterpret_cast<UnkPathCopy_b0255*>(outline), self->target)) {
                const CVector2D point = {touched.hit.point.x, touched.hit.point.y};
                UnkNode_lc75684 blank;
                UnkNode_lc75684 node = Place(blank, self, point, outline, index);
                *found = true;
                return node;
            }
        }
    }

    const CVector2D way = Scale(dir, (reach - distance) * 2.0f);
    UnkQuery_lc74e4c swept(pos, nullptr);
    UnkLavaDropsShape_A2_b71 shape(g_unk_710164b9b0, 1.0f);
    const CVector2D end = Add(way, pos);
    const CVector2D start = Add(dir, pos);
    const CVector2D delta = Sub(end, start);
    Matrix44 xf = {};
    xf.m[15] = 1.0f;
    xf.m[10] = 1.0f;
    xf.m[5] = 1.0f;
    xf.m[0] = 1.0f;
    xf.m[3] = start.x;
    xf.m[7] = start.y;
    xf.m[11] = 0.0f;
    if (SweepShapeAgainstCollisionTree(self->tree, self->mask, reinterpret_cast<UnkShape*>(&shape),
                                       reinterpret_cast<const UnkMtx44*>(&xf), reinterpret_cast<const Vec2*>(&delta),
                                       &swept, false)) {
        const UnkHitRef_lc74e4c object = swept.hit.object;
        const UnkHitRef_lc74e4c other = swept.hit.field_0x8;
        const u32 handle = swept.hit.handle;
        UnkWorld_lc74e4c* world = object.ptr->owner->world;
        if ((world != nullptr) & (world->vf_0x18() == 0x10)) {
            const CVector3D& normal = swept.hit.normal;
            UnkStruct_0x48* outline = ResolveHandleToPoolSlot(world->Outlines(), handle);
            const u32 index = handle & 0xffff;
            const CVector2D point = {swept.hit.point.x, swept.hit.point.y};
            // The circle's edge met the outline there; find where the ray itself does, from just outside it.
            const CVector2D from = Add(point, Flat(normal));
            const UnkCast_lc74e4c into(from, Add(Scale(dir, 2.0f), from));
            UnkQuery_lc74e4c met(pos, nullptr);
            const bool hit =
                fn_7100d5c518(self->tree, self->mask, reinterpret_cast<const UnkBox*>(&into), &met, 2);
            CVector2D place = point;
            if (hit) {
                place.x = met.hit.point.x;
                place.y = met.hit.point.y;
            }
            UnkNode_lc75684 node;
            return Place(node, self, place, outline, index);
        }
    }
    return UnkNode_lc75684();
}
