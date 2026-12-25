// Unit 2177: walks an outline's edges from a contact, moving a copy of the contact's segment by an offset, and
// adds the corners it passes to a list of records and a list of points, each at its angle around a centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <algorithm>
#include <new>

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU109.h"
#include "game/malloc.h"
#include "types.h"

// A 2D vector whose copies are not trivial.
struct UnkVec2_lc6e8c4 {
    UnkVec2_lc6e8c4() {}
    UnkVec2_lc6e8c4(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_lc6e8c4(const UnkVec2_lc6e8c4& o) : x(o.x), y(o.y) {}
    UnkVec2_lc6e8c4& operator=(const UnkVec2_lc6e8c4& o) {
        x = o.x;
        y = o.y;
        return *this;
    }

    f32 x;
    f32 y;
};

static inline bool operator==(const UnkVec2_lc6e8c4& a, const UnkVec2_lc6e8c4& b) {
    return a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x && a.y - g_unk_7101647774 <= b.y &&
           a.y + g_unk_7101647774 >= b.y;
}

static inline bool IsApart(f32 a, f32 b, f32 tolerance) {
    return a - tolerance > b || a + tolerance < b;
}

static inline bool operator!=(const UnkVec2_lc6e8c4& a, const UnkVec2_lc6e8c4& b) {
    return IsApart(a.x, b.x, g_unk_7101647774) || IsApart(a.y, b.y, g_unk_7101647774);
}

static inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

// A segment without the last word of UnkSegment2D: the stack slots here have room for 0x14 bytes only.
struct UnkEdge_lc6e8c4 {
    // The segment constructor (fn_7100125b1c), as base/math/UnkSegment2D.h binds it.
    UnkEdge_lc6e8c4(const UnkVec2_lc6e8c4& s, const UnkVec2_lc6e8c4& e) asm("fn_7100125b1c");
    UnkEdge_lc6e8c4(const UnkEdge_lc6e8c4& o) : start(o.start), end(o.end), length(-1.0f) {}

    UnkEdge_lc6e8c4& operator=(const UnkEdge_lc6e8c4& o) {
        fn_7100125b44(reinterpret_cast<UnkSegment2D*>(this), reinterpret_cast<const UnkSegment2D*>(&o));
        return *this;
    }
    UnkVec2Result Normal() const { return fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(this)); }

    UnkVec2_lc6e8c4 start;
    UnkVec2_lc6e8c4 end;
    f32 length;  // negative until it is computed
};
static_assert(sizeof(UnkEdge_lc6e8c4) == 0x14, "UnkEdge_lc6e8c4 layout");

struct UnkVertex_lc6e8c4 {
    UnkVec2_lc6e8c4 pos;
    f32 field_0x8;
};

// An outline in the world's pool: a run of vertices, closed or open.
struct UnkOutline_lc6e8c4 {
    UnkVertex_lc6e8c4* vertices;
    u32 count;
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    u32 EdgeCount() const { return count - ((closed == 0) & (count != 0)); }
    u32 LastEdge() const { return EdgeCount() - 1; }
    u32 NextEdge(u32 i) const { return LastEdge() == i ? 0 : i + 1; }
    u32 PreviousEdge(u32 i) const { return (i == 0 ? EdgeCount() : i) - 1; }
    const UnkVec2_lc6e8c4& EdgeEnd(u32 i) const {
        return count - 1 == i ? vertices[0].pos : vertices[i + 1].pos;
    }
    UnkEdge_lc6e8c4 Edge(u32 i) const { return UnkEdge_lc6e8c4(vertices[i].pos, EdgeEnd(i)); }
};

// The edge after edge `i`, or the empty one at its end when the outline stops there.
static inline UnkEdge_lc6e8c4 EdgeAfter(const UnkOutline_lc6e8c4* outline, u32 i) {
    if (outline->closed || outline->LastEdge() > i)
        return outline->Edge(outline->NextEdge(i));
    UnkEdge_lc6e8c4 edge = outline->Edge(i);
    return UnkEdge_lc6e8c4(edge.end, edge.end);
}

// The parts of a record that are copied on their own.
struct UnkWord_lc6e8c4 {
    UnkWord_lc6e8c4(u32 v) : value(v) {}
    UnkWord_lc6e8c4(const UnkWord_lc6e8c4& o) : value(o.value) {}

    u32 value;
};
struct UnkFlags_lc6e8c4 {
    UnkFlags_lc6e8c4(u16 v) : value(v) {}
    UnkFlags_lc6e8c4(const UnkFlags_lc6e8c4& o) : value(o.value) {}

    u16 value;
};

struct UnkRecord_lc6e8c4 {
    UnkRecord_lc6e8c4(const UnkVec2_lc6e8c4& p, f32 a, const UnkOutline_lc6e8c4* o, u32 e)
        : pos(p), z(0.0f), angle(a), outline(o), edge(e), field_0x1c(0), field_0x20(0), field_0x24(0x100) {}

    UnkVec2_lc6e8c4 pos;
    f32 z;
    f32 angle;
    const UnkOutline_lc6e8c4* outline;  // 0x10
    u32 edge;                           // 0x18
    UnkWord_lc6e8c4 field_0x1c;
    u32 field_0x20;
    UnkFlags_lc6e8c4 field_0x24;
};
static_assert(sizeof(UnkRecord_lc6e8c4) == 0x28, "UnkRecord_lc6e8c4 layout");

static inline bool operator==(const UnkRecord_lc6e8c4& a, const UnkRecord_lc6e8c4& b) {
    return IsNear(a.pos.x, b.pos.x, 1.0f) && IsNear(a.pos.y, b.pos.y, 1.0f) && a.angle == b.angle &&
           a.outline == b.outline;
}

// A contact on an outline.
struct UnkContact_lc6e8c4 {
    UnkContact_lc6e8c4()
        : field_0x0(nullptr), field_0x8(nullptr), handle(-1), position{0.0f, 0.0f, 0.0f},
          field_0x20{0, 0, 0, 0, 0, 0, 0, 0, 0} {}

    u32 Edge() const { return static_cast<u16>(handle); }

    void* field_0x0;
    void* field_0x8;
    s32 handle;                      // 0x10, the edge in its low half
    base::math::CVector3D position;  // 0x14
    u32 field_0x20[9];
};
static_assert(sizeof(UnkContact_lc6e8c4) == 0x48, "UnkContact_lc6e8c4 layout");

// A contact, and whether a walk has already used it.
struct UnkNode_lc6e8c4 {
    UnkNode_lc6e8c4() : used(false) {}

    UnkContact_lc6e8c4 contact;
    bool used;  // 0x48
};
static_assert(sizeof(UnkNode_lc6e8c4) == 0x50, "UnkNode_lc6e8c4 layout");

// An in-place array: the values follow the count, at a multiple of four.
template <class T, u32 N>
struct UnkInPlaceArray_lc6e8c4 {
    UnkInPlaceArray_lc6e8c4() : count(0) {}

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
    // Takes the last value off; it stays readable until the next one is added.
    T& PopBack() {
        --count;
        return begin()[count];
    }

    bool Contains(const T& value) { return std::find(begin(), end(), value) != end(); }
    void Add(const T& value) {
        new (&begin()[count]) T(value);
        ++count;
    }
    bool AddUnique(const T& value) {
        if (Contains(value))
            return false;
        Add(value);
        return true;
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

using UnkRecords_lc6e8c4 = UnkInPlaceArray_lc6e8c4<UnkRecord_lc6e8c4, 100>;
using UnkPoints_lc6e8c4 = UnkInPlaceArray_lc6e8c4<UnkVec2_lc6e8c4, 100>;
using UnkNodes_lc6e8c4 = UnkInPlaceArray_lc6e8c4<UnkNode_lc6e8c4, 16>;

struct UnkWorld_lc6e8c4 {
    u8 pad_0x0[0xa8];
    u8 pool[8];  // 0xa8
};

static inline UnkVec2_lc6e8c4 ToVec2(const base::math::CVector3D& v) {
    UnkVec2_lc6e8c4 out;
    fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&out), &v);
    return out;
}

static inline f32 RoundToInteger(f32 v) {
    return v >= 0.0f ? floorf(v + 0.5f) : ceilf(v - 0.5f);
}

// A cosine to three places, or to six near the ends of its range, where it changes slowly.
static inline f32 RoundCosine(f32 v) {
    if (v > 0.97f || v < -0.97f)
        return RoundToInteger(v * 1000000.0f) * 0.000001f;
    return RoundToInteger(v * 1000.0f) * 0.001f;
}

static inline f32 Dot(const UnkVec2_lc6e8c4& a, const UnkVec2Result& b) {
    return a.x * b.x + a.y * b.y;
}

struct UnkScan_lc6e8c4 {
    u8 pad_0x0[0x150];
    UnkVec2_lc6e8c4 center;     // 0x150
    UnkVec2_lc6e8c4 direction;  // 0x158

    // The unit vector from the centre to a point.
    UnkVec2_lc6e8c4 DirectionTo(const UnkVec2_lc6e8c4& p) const {
        UnkVec2_lc6e8c4 d(p.x - center.x, p.y - center.y);
        f32 length = sqrtf(d.x * d.x + d.y * d.y);
        if (length != 0.0f) {
            d.x /= length;
            d.y /= length;
        }
        return d;
    }
    f32 AngleOf(const UnkVec2_lc6e8c4& d) const { return RoundCosine(d.x * direction.x + d.y * direction.y); }
    f32 AngleTo(const UnkVec2_lc6e8c4& p) const { return AngleOf(DirectionTo(p)); }
};

bool fn_7100c7221c(UnkNoArg, const UnkEdge_lc6e8c4* segment, UnkOutline_lc6e8c4* outline, u32 start,
                   UnkNodes_lc6e8c4* nodes, u32* found);

template <class T, u32 N>
static inline void AddAll(UnkInPlaceArray_lc6e8c4<T, N>* to, UnkInPlaceArray_lc6e8c4<T, N>& from) {
    for (T value : from)
        to->AddUnique(value);
}

template <class T, u32 N>
static inline void MoveAllFromBack(UnkInPlaceArray_lc6e8c4<T, N>* to, UnkInPlaceArray_lc6e8c4<T, N>& from) {
    while (from.count != 0)
        to->AddUnique(from.PopBack());
}

// Adds a corner's record, and its point when the record was not there yet.
static inline void AddCorner(UnkVec2_lc6e8c4 p, f32 angle, const UnkOutline_lc6e8c4* outline, u32 edge,
                             UnkRecords_lc6e8c4* records, UnkPoints_lc6e8c4* points) {
    if (records->AddUnique(UnkRecord_lc6e8c4(p, angle, outline, edge)))
        points->AddUnique(p);
}
static inline void AddNewCorner(UnkVec2_lc6e8c4 p, f32 angle, const UnkOutline_lc6e8c4* outline, u32 edge,
                                UnkRecords_lc6e8c4* records, UnkPoints_lc6e8c4* points) {
    if (records->AddUnique(UnkRecord_lc6e8c4(p, angle, outline, edge)))
        points->Add(p);
}

// Marks a node as used, and adds its record and point unless it was used already or its record is there.
static inline void AddNode(UnkNodes_lc6e8c4* nodes, u32 node, const UnkRecord_lc6e8c4& record, const UnkVec2_lc6e8c4& p,
                           UnkRecords_lc6e8c4* records, UnkPoints_lc6e8c4* points) {
    if (!records->Contains(record) && !nodes->At(node).used) {
        records->Add(record);
        points->Add(p);
    }
    nodes->At(node).used = true;
}

bool fn_7100c6e8c4(const UnkScan_lc6e8c4* self, UnkWorld_lc6e8c4* world, const UnkEdge_lc6e8c4* segment,
                   const UnkContact_lc6e8c4* contact, bool forward, bool whole, const UnkVec2_lc6e8c4* offset,
                   u32 first_node, bool increasing, UnkNodes_lc6e8c4* nodes, UnkRecords_lc6e8c4* records,
                   UnkPoints_lc6e8c4* points) {
    auto* outline = reinterpret_cast<UnkOutline_lc6e8c4*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(world->pool), contact->handle));
    u32 edge = contact->Edge();
    UnkEdge_lc6e8c4 current(*segment);
    UnkVec2_lc6e8c4 origin(segment->start);
    UnkEdge_lc6e8c4 next = EdgeAfter(outline, edge);
    f32 contact_angle = self->AngleTo(ToVec2(contact->position));

    UnkRecords_lc6e8c4 back_records;
    UnkPoints_lc6e8c4 back_points;
    UnkRecords_lc6e8c4 front_records;
    UnkPoints_lc6e8c4 front_points;

    UnkVec2_lc6e8c4 start(current.start);
    UnkVec2_lc6e8c4 end(current.end);
    bool cut_short = false;
    for (;;) {
        UnkVec2_lc6e8c4 to_start = self->DirectionTo(start);
        f32 start_angle = self->AngleOf(to_start);
        f32 end_angle = self->AngleTo(end);
        f32 facing = RoundCosine(Dot(to_start, current.Normal()));

        if (whole) {
            if (facing < 0.0f || IsNear(facing, 0.0f, 0.001f)) {
                AddCorner(start, start_angle, outline, edge, records, points);
                AddCorner(end, end_angle, outline, edge, records, points);
            } else {
                points->AddUnique(start);
                points->AddUnique(end);
            }
            if (edge == outline->LastEdge())
                break;
            ++edge;
        } else if (forward) {
            u32 found = 0;
            cut_short = fn_7100c7221c(UnkNoArg(), &current, outline, first_node, nodes, &found);
            if (cut_short) {
                u32 node = found;
                UnkVec2_lc6e8c4 p = ToVec2(nodes->At(node).contact.position);
                UnkRecord_lc6e8c4 record(p, self->AngleTo(p), outline, edge);
                AddNode(nodes, node, record, p, &front_records, &front_points);
                break;
            }
            AddNewCorner(end, end_angle, outline, edge, &front_records, &front_points);
            if (!outline->closed && edge == outline->LastEdge()) {
                cut_short = true;
                break;
            }
            edge = outline->NextEdge(edge);
        } else {
            u32 found = 0;
            cut_short = fn_7100c7221c(UnkNoArg(), &current, outline, first_node, nodes, &found);
            if (cut_short) {
                u32 node = found;
                UnkVec2_lc6e8c4 p = ToVec2(nodes->At(node).contact.position);
                UnkRecord_lc6e8c4 record(p, self->AngleTo(p), outline, 0);
                AddNode(nodes, node, record, p, &back_records, &back_points);
                break;
            }
            AddNewCorner(start, start_angle, outline, edge, &back_records, &back_points);
            if (!outline->closed && edge == 0) {
                cut_short = true;
                break;
            }
            edge = outline->PreviousEdge(edge);
        }

        current = outline->Edge(edge);
        current.start.x += offset->x;
        current.start.y += offset->y;
        current.end.x += offset->x;
        current.end.y += offset->y;
        start = current.start;
        end = current.end;
        if (!(origin != current.start))
            break;
    }

    if (!cut_short) {
        if (whole)
            return true;
        f32 next_angle = self->AngleTo(next.end);
        if (increasing) {
            if (!(next_angle >= contact_angle))
                return false;
            if (forward) {
                AddAll(records, front_records);
                AddAll(points, front_points);
            } else {
                MoveAllFromBack(records, back_records);
                MoveAllFromBack(points, back_points);
            }
        } else {
            if (!(next_angle < contact_angle))
                return false;
            if (forward) {
                AddAll(records, front_records);
                AddAll(points, front_points);
            } else {
                MoveAllFromBack(records, back_records);
                MoveAllFromBack(points, back_points);
            }
        }
        return true;
    }
    if (whole)
        return true;
    if (forward) {
        AddAll(records, front_records);
        AddAll(points, front_points);
    } else {
        MoveAllFromBack(records, back_records);
        MoveAllFromBack(points, back_points);
    }
    return true;
}
