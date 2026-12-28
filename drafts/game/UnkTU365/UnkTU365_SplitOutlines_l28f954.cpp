// Unit 365 (navmesh::CNavMeshGenerator): splits each outline's edges where the source edges touch or
// cross them, snapping crossings to the grid, and keeps the refined outlines. Returns the number of
// edges gained.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkTileOutline.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

extern const f32 g_unk_7101648c88;  // the grid cell crossings snap to

static inline const CVector2D& XY(const UnkTilePoint& p) { return reinterpret_cast<const CVector2D&>(p); }

// An open outline has one edge fewer than it has points.
static inline u32 EdgeCount(const UnkTileOutline* outline) {
    bool open = reinterpret_cast<const u8&>(outline->field_0x2c) == 0;
    u32 count = outline->points.count;
    bool nonempty = count != 0;
    return count - static_cast<u32>(nonempty & open);
}

// Whether edge i is the outline's last one.
static inline bool IsLastEdge(const UnkTileOutline* outline, u64 i) {
    u32 count = outline->points.count;
    return count > 1 && i == count - !outline->field_0x2c - 1;
}

static inline const UnkTilePoint& PointAt(UnkTileOutline* outline, u32 i) {
    return *static_cast<const UnkTilePoint*>(fn_7100118950(reinterpret_cast<UnkPointSet_b61*>(outline), i));
}

// The outlines kept, with a flag set when one is added.
struct UnkOutlineList_l28f954 {
    UnkTileOutline* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
    u8 pad_0x28[0x10];
    bool changed;  // 0x38

    // Out of line: grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");
};

// Copies the outline; the bounds are recomputed on next use.
static inline void CopyOutline(UnkTileOutline* to, const UnkTileOutline& from) {
    fn_710011d8b4(reinterpret_cast<UnkPart0*>(&to->points), reinterpret_cast<const UnkPart0*>(&from.points));
    to->field_0x28 = from.field_0x28;
    to->field_0x2c = from.field_0x2c;
    to->field_0x2d = true;
    to->min.x = 3.4028235e38f;
    to->min.y = 3.4028235e38f;
    to->max.x = -3.4028235e38f;
    to->max.y = -3.4028235e38f;
    to->field_0x40 = from.field_0x40;
}

// Appends a copy and flags the list.
static inline void AppendCopy(UnkOutlineList_l28f954* self, const UnkTileOutline& value) {
    u32 n = self->count;
    u32 cap = self->capacity;
    if (cap <= n && self->step != 0)
        cap = (n / self->step + 1) * self->step;
    // Appending past the largest signed capacity hangs, as the original does.
    if ((s32)n >= (s32)cap)
        for (;;) {
        }
    self->Reserve(cap);
    CopyOutline(&self->data[self->count], value);
    self->changed = true;
    ++self->count;
}

// A split point, copied member by member.
struct UnkSplitPoint_l28f954 {
    f32 x;
    f32 y;

    UnkSplitPoint_l28f954(const CVector2D& v) : x(v.x), y(v.y) {}
    UnkSplitPoint_l28f954(const UnkSplitPoint_l28f954& other) : x(other.x), y(other.y) {}
};

// The split points found, for the caller.
struct UnkSplitPoints_l28f954 {
    UnkSplitPoint_l28f954* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    void PushBack(const CVector2D& value) {
        u32 n = count;
        u32 cap = capacity;
        u32 new_capacity = cap;
        if (cap <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        UnkSplitPoint_l28f954* p;
        if (cap < new_capacity) {
            p = static_cast<UnkSplitPoint_l28f954*>(
                allocator->Allocate((u64)new_capacity * sizeof(UnkSplitPoint_l28f954), 8, flags));
            if (data) {
                UnkSplitPoint_l28f954* src = data;
                UnkSplitPoint_l28f954* dst = p;
                for (u32 i = 0; i < count; ++i, ++dst, ++src)
                    new (dst) UnkSplitPoint_l28f954(*src);
                allocator->Free(data);
            }
            n = count;
            data = p;
            capacity = new_capacity;
        } else {
            p = data;
        }
        new (&p[n]) UnkSplitPoint_l28f954(value);
        ++count;
    }
};

// A source edge: two points, then the next edge (UnkNode30_l291390's layout).
struct UnkSourceEdge_l28f954 {
    u8 pad_0x0[0xc];
    UnkTilePoint a;  // 0xc
    u8 pad_0x18[0xc];
    UnkTilePoint b;               // 0x24
    UnkSourceEdge_l28f954* next;  // 0x30
};

struct UnkShape_l28f954 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
    u8 pad_0x8[0xa0];
    UnkTileOutline* outlines;  // 0xa8
    u32 outline_count;         // 0xb0
};

struct UnkSource_l28f954 {
    u8 pad_0x0[0x158];
    UnkShape_l28f954* shape;
};

static inline bool NearEps(f32 a, f32 b) {
    f32 lo = a - g_unk_7101647774;
    f32 hi = g_unk_7101647774 + a;
    return (lo <= b) & (hi >= b);
}

static inline bool Near1(f32 a, f32 b) { return a - 1.0f <= b && a + 1.0f >= b; }

static inline bool Near1(const CVector2D& a, const CVector2D& b) { return Near1(a.x, b.x) && Near1(a.y, b.y); }

static inline f32 DistSq(const CVector2D& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

// A coordinate rounded to the nearest multiple of the cell, away from zero on a tie.
static inline f32 Snap(f32 v) {
    f32 a = __builtin_fabsf(v);
    f32 s = g_unk_7101648c88 * (f32)(s32)(a / g_unk_7101648c88);
    f32 r = a - s > g_unk_7101648c88 * 0.5f ? g_unk_7101648c88 + s : s;
    return r * (f32)((v > 0.0f) - (v < 0.0f));
}

struct UnkPointNode_l28f954 {
    CVector2D p;
    UnkPointNode_l28f954* next;
};

// The points on one edge, ordered from its start to its end.
struct UnkPointList_l28f954 {
    UnkPointNode_l28f954* head = nullptr;
    UnkPointNode_l28f954* tail = nullptr;
    u32 count = 0;
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 0x13;

    ~UnkPointList_l28f954() {
        for (UnkPointNode_l28f954* n = head; n;) {
            UnkPointNode_l28f954* next = n->next;
            allocator->Free(n);
            n = next;
        }
    }

    bool Contains(const CVector2D& p) const {
        for (UnkPointNode_l28f954* n = head; n; n = n->next)
            if (NearEps(n->p.x, p.x) && NearEps(n->p.y, p.y))
                return true;
        return false;
    }

    s32 Find(const CVector2D& p) const {
        u32 i = 0;
        for (UnkPointNode_l28f954* n = head; n; n = n->next, ++i)
            if (NearEps(n->p.x, p.x) && NearEps(n->p.y, p.y))
                return static_cast<s32>(i);
        return -1;
    }

    UnkPointNode_l28f954* NewNode(const CVector2D& p) {
        UnkPointNode_l28f954* n = static_cast<UnkPointNode_l28f954*>(allocator->Allocate(0x10, 8, flags));
        if (n) {
            n->p.x = p.x;
            n->p.y = p.y;
            n->next = nullptr;
        }
        return n;
    }

    void PushBack(const CVector2D& p) {
        UnkPointNode_l28f954* n = NewNode(p);
        if (!n)
            return;
        if (count == 0) {
            head = tail = n;
            count = 1;
        } else {
            tail->next = n;
            n->next = nullptr;
            tail = n;
            ++count;
        }
    }

    void PushFront(const CVector2D& p) {
        UnkPointNode_l28f954* n = NewNode(p);
        if (!n)
            return;
        if (count == 0) {
            head = tail = n;
            count = 1;
        } else {
            n->next = head;
            head = n;
            ++count;
        }
    }

    void InsertBefore(UnkPointNode_l28f954* at, const CVector2D& p) {
        UnkPointNode_l28f954* prev = nullptr;
        for (UnkPointNode_l28f954* n = head; n; prev = n, n = n->next) {
            if (n != at)
                continue;
            if (!prev) {
                PushFront(p);
            } else if (count == 0) {
                PushBack(p);
            } else {
                UnkPointNode_l28f954* node = NewNode(p);
                if (!node)
                    return;
                UnkPointNode_l28f954* after = prev->next;
                prev->next = node;
                node->next = after;
                if (!after)
                    tail = node;
                ++count;
            }
            return;
        }
    }
};

// Adds a point, keeping the list ordered by falling distance from `end`.
static inline void InsertByDistance(UnkPointList_l28f954& list, const CVector2D& p, const CVector2D& end) {
    UnkPointNode_l28f954* at = list.head;
    while (at && !(DistSq(end, p) > DistSq(end, at->p)))
        at = at->next;
    if (at)
        list.InsertBefore(at, p);
    else
        list.PushBack(p);
}

// Whether p splits the segment: on it, away from its ends and from the points already found.
static inline bool Splits(const UnkSegment2D& seg, const CVector2D& p, const UnkPointList_l28f954& list) {
    return !list.Contains(p) && !Near1(seg.start, p) && !Near1(seg.end, p) &&
           fn_7100125c64(&seg, &p, false, 1.0f);
}

// What a pair test fills on a hit.
struct UnkCrossing_l28f954 {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    u32 field_0x24;
    u32 flags;
};

static inline bool Contains(const UnkTileOutline* outline, const CVector2D& p) {
    return p.x >= outline->min.x && p.x <= outline->max.x && p.y >= outline->min.y && p.y <= outline->max.y;
}

s32 fn_710028f954(UnkNoArg, UnkCollisionObject* entry, base::UnkVtableList<UnkNode30_l291390>* edges,
                  UnkPart_l291390* part, void* extra) {
    UnkShape_l28f954* shape = reinterpret_cast<UnkSource_l28f954*>(entry)->shape;
    if (!shape || shape->vf_0x18() != 0x10)
        return 0;

    UnkOutlineList_l28f954* out = reinterpret_cast<UnkOutlineList_l28f954*>(part);
    UnkSplitPoints_l28f954* points = static_cast<UnkSplitPoints_l28f954*>(extra);
    s32 added = 0;
    for (UnkTileOutline *poly = shape->outlines, *end = poly + shape->outline_count; poly != end; ++poly) {
        UnkTileOutline outline;
        if (poly->field_0x2d)
            fn_7100119b88(reinterpret_cast<UnkPolygon2D*>(poly));

        for (u64 i = 0; i < EdgeCount(poly); ++i) {
            const UnkTilePoint& from = poly->points.data[i];
            UnkSegment2D seg(XY(from), XY(i == poly->points.count - 1 ? poly->points.data[0] : (&from)[1]));
            const CVector2D seg_end = seg.end;
            UnkPointList_l28f954 list;

            for (UnkSourceEdge_l28f954* e = reinterpret_cast<UnkSourceEdge_l28f954*>(edges->head); e; e = e->next) {
                UnkSegment2D other(XY(e->a), XY(e->b));
                bool start_off = !Contains(poly, other.start) || !Splits(seg, other.start, list);
                if (!start_off) {
                    if (list.Find(other.start) < 0) {
                        if (points)
                            points->PushBack(other.start);
                        InsertByDistance(list, other.start, seg_end);
                    }
                }
                if (Splits(seg, other.end, list)) {
                    if (list.Find(other.end) < 0) {
                        if (points)
                            points->PushBack(other.end);
                        InsertByDistance(list, other.end, seg_end);
                    }
                    continue;
                }
                // A crossing is looked for only when neither end of the source edge splits this one.
                if (!start_off)
                    continue;

                UnkCrossing_l28f954 hit = {};
                if (!fn_710012be70(&seg, &other, reinterpret_cast<UnkContact_710012be70*>(&hit), false, 0.0f))
                    continue;
                CVector2D q;
                fn_710007b430(&q, &hit.point);
                CVector2D snapped;
                snapped.x = Snap(q.x);
                snapped.y = Snap(q.y);
                if (list.Find(snapped) >= 0)
                    continue;
                if (points)
                    points->PushBack(snapped);
                InsertByDistance(list, snapped, seg_end);
            }

            if (list.Find(seg_end) < 0)
                list.PushBack(seg_end);

            for (UnkPointNode_l28f954* n = list.head; n; n = n->next) {
                if (IsLastEdge(poly, i) && outline.points.count != 0 && !n->next &&
                    Near1(n->p, XY(outline.points.data[0])))
                    continue;
                if (outline.points.count >= 2) {
                    const UnkTilePoint& p1 = PointAt(&outline, outline.points.count - 1);
                    CVector2D last = {p1.x, p1.y};
                    const UnkTilePoint& p2 = PointAt(&outline, outline.points.count - 2);
                    CVector2D prev = {p2.x, p2.y};
                    if (Near1(n->p, last) || Near1(n->p, prev))
                        continue;
                } else if (outline.points.count != 0) {
                    if (Near1(n->p, XY(PointAt(&outline, outline.points.count - 1))))
                        continue;
                }
                UnkTilePoint point = {n->p.x, n->p.y, 0.0f};
                fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
            }
        }

        fn_7100119f98(&outline, true);
        if (EdgeCount(&outline) > 2) {
            AppendCopy(out, outline);
            s32 gained = EdgeCount(&outline) - EdgeCount(poly);
            added += gained > 0 ? gained : 0;
        }
    }
    return added;
}
