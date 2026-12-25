// Unit 2177: joins the recorded events (corners at an angle around a centre) into one path, from a cursor that
// follows the outlines' edges, jumps to the next event or casts away from the centre until every event is used.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/malloc.h"
#include "types.h"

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

static inline bool IsApart(f32 a, f32 b, f32 tolerance) {
    return a - tolerance > b || a + tolerance < b;
}

static inline bool operator!=(const UnkVec2_lc72708& a, const UnkVec2_lc72708& b) {
    return IsApart(a.x, b.x, g_unk_7101647774) || IsApart(a.y, b.y, g_unk_7101647774);
}

static inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline bool IsNear(const UnkVec2_lc72708& a, const UnkVec2_lc72708& b, f32 tolerance) {
    return IsNear(a.x, b.x, tolerance) && IsNear(a.y, b.y, tolerance);
}

static inline UnkVec2_lc72708 ToVec2(const base::math::CVector3D& v) {
    UnkVec2_lc72708 out;
    fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&out), &v);
    return out;
}

// A segment without the last word of UnkSegment2D: the stack slots here have room for 0x14 bytes only.
struct UnkEdge_lc72708 {
    UnkEdge_lc72708() : start(0.0f, 0.0f), end(0.0f, 0.0f), length(-1.0f) {}
    // The segment constructor (fn_7100125b1c), as base/math/UnkSegment2D.h binds it.
    UnkEdge_lc72708(const UnkVec2_lc72708& s, const UnkVec2_lc72708& e) asm("fn_7100125b1c");
    UnkEdge_lc72708(const UnkEdge_lc72708& o) : start(o.start), end(o.end), length(-1.0f) {}

    UnkEdge_lc72708& operator=(const UnkEdge_lc72708& o) {
        fn_7100125b44(reinterpret_cast<UnkSegment2D*>(this), reinterpret_cast<const UnkSegment2D*>(&o));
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
    const UnkVec2_lc72708& EdgeEnd(u32 i) const {
        return count - 1 == i ? vertices[0].pos : vertices[i + 1].pos;
    }
    UnkEdge_lc72708 Edge(u32 i) const { return UnkEdge_lc72708(vertices[i].pos, EdgeEnd(i)); }
};

// The edge after edge `i`, or the empty one at its end when the outline stops there.
static inline UnkEdge_lc72708 EdgeAfter(const UnkOutline_lc72708* outline, u32 i) {
    if (outline->closed || outline->LastEdge() > i)
        return outline->Edge(outline->NextEdge(i));
    UnkEdge_lc72708 edge = outline->Edge(i);
    return UnkEdge_lc72708(edge.end, edge.end);
}

struct UnkRecord_lc72708 {
    UnkRecord_lc72708()
        : pos(0.0f, 0.0f), side(0), angle(0.0f), outline(nullptr), edge(0), field_0x1c(0.0f, 0.0f), used(false),
          valid(false) {}
    UnkRecord_lc72708(const UnkVec2_lc72708& p, u32 s, f32 a, const UnkOutline_lc72708* o, u32 e, u8 is_used = 0,
                      u8 is_valid = 1)
        : pos(p), side(s), angle(a), outline(o), edge(e), field_0x1c(0.0f, 0.0f), used(is_used), valid(is_valid) {}

    // Goes to a place on the outline it is on.
    void MoveTo(const UnkVec2_lc72708& p, u32 s, f32 a, u32 e) {
        pos = p;
        side = s;
        angle = a;
        edge = e;
        field_0x1c = UnkVec2_lc72708(0.0f, 0.0f);
    }

    UnkVec2_lc72708 pos;
    u32 side;
    f32 angle;
    const UnkOutline_lc72708* outline;  // 0x10
    u32 edge;                           // 0x18
    UnkVec2_lc72708 field_0x1c;
    u8 used;  // 0x24
    u8 valid;
};
static_assert(sizeof(UnkRecord_lc72708) == 0x28, "UnkRecord_lc72708 layout");

static inline bool operator==(const UnkRecord_lc72708& a, const UnkRecord_lc72708& b) {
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

static inline f32 RoundToInteger(f32 v) {
    return v >= 0.0f ? floorf(v + 0.5f) : ceilf(v - 0.5f);
}

// A cosine to three places, or to six near the ends of its range, where it changes slowly.
static inline f32 RoundCosine(f32 v) {
    if (v > 0.97f || v < -0.97f)
        return RoundToInteger(v * 1000000.0f) * 0.000001f;
    return RoundToInteger(v * 1000.0f) * 0.001f;
}

// The same with four places.
static inline f32 RoundCosineFine(f32 v) {
    if (v > 0.97f || v < -0.97f)
        return RoundToInteger(v * 1000000.0f) * 0.000001f;
    return RoundToInteger(v * 10000.0f) * 0.0001f;
}

static inline f32 Dot(const UnkVec2_lc72708& a, const UnkVec2Result& b) {
    return a.x * b.x + a.y * b.y;
}

struct UnkScan_lc72708 {
    u8 pad_0x0[0xd8];
    u8 pool[8];  // 0xd8
    u8 pad_0xe0[0x70];
    UnkVec2_lc72708 center;                                 // 0x150
    UnkVec2_lc72708 direction;                              // 0x158
    u8 pad_0x160[0x18];                                     // 0x160
    UnkEvents_lc72708 events;                               // 0x178
    UnkInPlaceArray_lc72708<UnkRecord_lc72708, 300> path;   // 0x305c
    const UnkOutline_lc72708* target;                       // 0x5f40
    s32 max_steps;                                          // 0x5f48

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

static inline bool FindCrossing(const UnkEdge_lc72708& a, const UnkEdge_lc72708& b, UnkCrossing_lc72708* out) {
    return fn_710012be70(a.Segment(), b.Segment(), reinterpret_cast<UnkContact_710012be70*>(out), false, 1.0f);
}

struct UnkPathCopy_b0255;
static inline bool IsInside(const UnkOutline_lc72708* outline, const UnkOutline_lc72708* other) {
    return fn_7100118ef0(reinterpret_cast<UnkPathCopy_b0255*>(const_cast<UnkOutline_lc72708*>(outline)),
                         const_cast<UnkOutline_lc72708*>(other));
}

// The place reached from `from` along its ray from the centre; `taken` is set when that is the next event's.
UnkRecord_lc72708 fn_7100c74e4c(UnkScan_lc72708* self, UnkVec2_lc72708 from, const UnkOutline_lc72708* outline,
                                bool outward, bool* taken);
void fn_7100c75684(UnkScan_lc72708* self, UnkRecord_lc72708* place, const UnkRecord_lc72708* next,
                   const UnkEdge_lc72708* edge, UnkVec2_lc72708 end, f32 distance, f32 next_distance);

bool fn_7100c72708(UnkScan_lc72708* self, UnkRecord_lc72708* cursor) {
    UnkEvents_lc72708& events = self->events;
    auto& path = self->path;
    s32 steps = 0;
    while (events.HasUnused()) {
        if (steps > self->max_steps)
            return false;
        ++steps;

        if (!path.Contains(*cursor))
            path.AddUnique(*cursor);

        UnkRecord_lc72708 next = events.FirstUnused();
        if (IsNear(cursor->pos, next.pos, 0.1f) && cursor->angle == next.angle) {
            if (cursor->outline != next.outline) {
                *cursor = events.TakeFirstUnused();
                continue;
            }
            events.MarkFirstUnused();
            next = events.FirstUnused();
        }

        const UnkRecord_lc72708& last = events.Back();
        if (!IsNear(cursor->pos, last.pos, 0.1f) && cursor->angle == last.angle) {
            if (!path.Contains(last))
                path.AddUnique(last);
            break;
        }

        // The edge the cursor is on, or the one after it when the cursor stands at its end.
        u32 edge = cursor->edge;
        UnkEdge_lc72708 segment;
        if (cursor->outline) {
            if (edge == cursor->outline->EdgeCount())
                segment = cursor->outline->Edge(edge - 1);
            else
                segment = cursor->outline->Edge(edge);
        }
        if (IsNear(cursor->pos, segment.end, 0.1f)) {
            const UnkOutline_lc72708* outline = cursor->outline;
            if (outline->closed && cursor->edge == outline->LastEdge()) {
                segment = outline->Edge(outline->NextEdge(cursor->edge));
            } else if (!outline->closed && cursor->edge == outline->EdgeCount()) {
                segment = outline->Edge(0);
                if (!segment.Touches(next.pos) && next.angle != events.At(0).angle) {
                    bool taken = false;
                    UnkRecord_lc72708 place = fn_7100c74e4c(self, next.pos, next.outline, true, &taken);
                    if (place.valid) {
                        if (!path.Contains(place))
                            path.AddUnique(place);
                    }
                }
                events.MarkFirstUnused();
                *cursor = next;
                continue;
            } else {
                UnkEdge_lc72708 after = EdgeAfter(outline, cursor->edge);
                if (after.start != after.end)
                    segment = after;
            }
            if (cursor->edge < cursor->outline->LastEdge())
                edge = cursor->edge + 1;
            else
                edge = 0;
        }

        UnkVec2_lc72708 end(segment.end);
        UnkVec2_lc72708 to_end = self->DirectionTo(end);
        f32 facing = RoundCosine(Dot(to_end, segment.Normal()));
        f32 angle = RoundCosine(self->CosineOf(to_end));

        bool level = IsNear(facing, 0.0f, 0.01f);
        if (facing < 0.0f || level) {
            if (angle == next.angle) {
                f32 end_distance = self->SquaredDistanceTo(end);
                f32 next_distance = self->SquaredDistanceTo(next.pos);
                if (end_distance > next_distance) {
                    if (!segment.Touches(next.pos) && next.angle != events.At(0).angle) {
                        bool taken = false;
                        UnkRecord_lc72708 place = fn_7100c74e4c(self, next.pos, next.outline, true, &taken);
                        if (place.valid) {
                            if (!path.Contains(place))
                                path.AddUnique(place);
                            if (taken) {
                                events.MarkFirstUnused();
                                *cursor = place;
                                continue;
                            }
                        }
                    }
                    events.MarkFirstUnused();
                    *cursor = next;
                    continue;
                }
                if (IsNear(end, next.pos, 0.1f)) {
                    events.MarkFirstUnused();
                    *cursor = next;
                    continue;
                }
                if (cursor->outline == self->target) {
                    events.MarkFirstUnused();
                    *cursor = next;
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
                    next_distance = self->SquaredDistanceTo(next.pos);
                    if (angle != next.angle)
                        break;
                }
                const UnkOutline_lc72708* outline = cursor->outline;
                u32 on_edge = cursor->edge;
                u32 side = IsInside(self->Bounds(), outline);
                *cursor = UnkRecord_lc72708(end, side, angle, outline, on_edge);
                continue;
            }
            if (angle > next.angle) {
                // The edge's end lies past the next event: finds which of the two is nearer along the event's ray.
                UnkEdge_lc72708 ray(self->center, next.pos);
                UnkCrossing_lc72708 crossing = {};
                bool crosses = FindCrossing(ray, segment, &crossing);
                f32 next_distance = self->SquaredDistanceTo(next.pos);
                f32 distance;
                if (crosses) {
                    distance = self->SquaredDistanceTo(ToVec2(crossing.point));
                    if (IsNear(next.pos, ToVec2(crossing.point), 0.1f)) {
                        if (IsNear(cursor->pos, next.pos, 5.0f)) {
                            if (IsInside(next.outline, self->target))
                                events.MarkFirstUnused();
                            else
                                *cursor = events.FirstUnused();
                        } else {
                            *cursor = events.TakeFirstUnused();
                        }
                        continue;
                    }
                } else {
                    distance = self->SquaredDistanceTo(end);
                }
                if (distance > next_distance) {
                    UnkRecord_lc72708 place(next);
                    fn_7100c75684(self, &place, &next, &segment, end, distance, next_distance);
                    *cursor = place;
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
                        distance = self->SquaredDistanceTo(ToVec2(crossing.point));
                    else
                        distance = self->SquaredDistanceTo(end);
                    next_distance = self->SquaredDistanceTo(next.pos);
                    if (IsNear(distance, next_distance, 1.0f))
                        break;
                }
                if (arrived) {
                    events.MarkFirstUnused();
                    *cursor = next;
                    continue;
                }
                if (next.angle <= angle) {
                    UnkRecord_lc72708 place(next);
                    fn_7100c75684(self, &place, &next, &segment, end, distance, next_distance);
                    *cursor = place;
                } else {
                    cursor->MoveTo(end, next.side, angle, edge);
                }
                continue;
            }
            u8 used = cursor->used;
            u8 valid = cursor->valid;
            const UnkOutline_lc72708* outline = cursor->outline;
            u32 side = next.side;
            if (!IsInside(self->Bounds(), next.outline) && IsInside(self->Bounds(), outline))
                side = 1;
            if (valid) {
                if (IsNear(cursor->pos, end, 0.1f)) {
                    *cursor = events.TakeFirstUnused();
                    if (!segment.Touches(cursor->pos)) {
                        bool taken = false;
                        UnkRecord_lc72708 place =
                            fn_7100c74e4c(self, cursor->pos, cursor->outline, true, &taken);
                        if (place.valid) {
                            if (!path.Contains(place))
                                path.AddUnique(place);
                        }
                    }
                } else {
                    *cursor = UnkRecord_lc72708(end, side, angle, outline, edge, used, valid);
                }
                continue;
            }
            if (!IsInside(outline, next.outline)) {
                path.Back().side = 1;
                bool taken = false;
                UnkRecord_lc72708 place = fn_7100c74e4c(self, next.pos, next.outline, false, &taken);
                if (place.valid) {
                    if (!path.Contains(place))
                        path.AddUnique(place);
                }
            }
        } else {
            // The edge turns away from the centre: casts outward from the cursor.
            bool taken = false;
            UnkRecord_lc72708 place = fn_7100c74e4c(self, cursor->pos, cursor->outline, true, &taken);
            if (!(IsNear(place.pos, cursor->pos, 0.1f) && cursor->outline == place.outline)) {
                if (place.valid) {
                    if (IsNear(place.pos, next.pos, 5.0f)) {
                        *cursor = events.TakeFirstUnused();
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
                    *cursor = place;
                    continue;
                }
                if (taken) {
                    *cursor = place;
                    continue;
                }
                if (!IsInside(cursor->outline, next.outline)) {
                    path.Back().side = 1;
                    taken = false;
                    UnkRecord_lc72708 beyond = fn_7100c74e4c(self, next.pos, next.outline, true, &taken);
                    if (beyond.valid) {
                        if (!path.Contains(beyond))
                            path.AddUnique(beyond);
                    }
                    if (taken) {
                        events.MarkFirstUnused();
                        *cursor = beyond;
                        continue;
                    }
                }
            }
        }
        // Nothing leads on from the cursor: goes to the next event.
        *cursor = events.TakeFirstUnused();
    }
    return true;
}
