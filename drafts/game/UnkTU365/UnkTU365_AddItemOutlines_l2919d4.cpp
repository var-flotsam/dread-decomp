// UnkTU365 (navmesh::CNavMeshGenerator): outlines every breakable tile and every navigation item's collider on
// the grid, builds one collision object from the outlines and cuts it along the given polygons' segments into
// `out`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cmath>
#include <new>
#include "base/FixedVector.h"
#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/CBreakableTileGroup.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkTileOutline.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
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
        if (!(cap < new_capacity)) {
            p = data;
        } else {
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

inline bool Near1(const CVector2D& a, const CVector2D& b) { return Near1(a.x, b.x) && Near1(a.y, b.y); }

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
static inline bool Splits(UnkSegment2D seg, const CVector2D& p, const UnkPointList_l28f954& list) {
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

static inline bool Contains(const UnkTileOutline* outline, CVector2D p) {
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

using base::global::CRntVector;
using base::global::CStrId;
using base::math::Matrix44;

struct UnkQueryObj;
struct UnkTileEdges;
struct UnkNavRefreshList;
struct UnkWaterPlatformSource_laa55a4;
struct UnkWaterPlatformNavItem_laa55a4;
struct UnkKeyList_l292e20;

extern const f32 g_unk_7101648c88;  // The grid's step.

void fn_7100292e20(UnkNoArg, UnkKeyList_l292e20* out);
void fn_7100ca2ec4(UnkQueryObj* self, UnkTileEdges* out);
bool fn_71009c5c5c(char* p0, u32 p1);

struct UnkTileGroup_l2919d4 {
    u8 pad_0x0[0x40];
    u32 tile_count;  // 0x40
};

struct UnkGroupNode_l2919d4 {
    UnkTileGroup_l2919d4* group;
    UnkGroupNode_l2919d4* next;
};

// A point (as src/game/CBaseBigFistAIComponent/fn_71003e6530.cpp has it).
struct UnkVec3_71003e6530 {
    f32 x;
    f32 y;
    f32 z;
};

// The tile groups of the level.
struct UnkGroups_l2919d4 : base::UnkVtableList<UnkGroupNode_l2919d4> {
    UnkGroups_l2919d4() {
        vtable = g_unk_7101a21010 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkGroups_l2919d4() {
        vtable = g_unk_7101a21010 + 0x10;
        base::IAllocator* owner = allocator;
        for (UnkGroupNode_l2919d4* node = head; node;) {
            UnkGroupNode_l2919d4* next = node->next;
            owner->Free(node);
            node = next;
        }
    }
};

// An edge of a tile: its two points and a word set to -1.
struct UnkEdge_l2919d4 {
    f32 x0, y0, x1, y1;
    f32 field_0x10;

    UnkEdge_l2919d4() : x0(0.0f), y0(0.0f), x1(0.0f), y1(0.0f), field_0x10(-1.0f) {}
};

// A 0x48-byte polygon of unit 108: its vertices, then a cached length, flags, bounds and winding state.
struct UnkPolygon_l2919d4 {
    CRntVector<UnkVec3_71003e6530> vertices{7};
    f32 field_0x28 = 0.0f;
    bool closed = false;  // 0x2c
    bool dirty = true;    // 0x2d
    CVector2D bounds_min = {3.40282347e+38f, 3.40282347e+38f};    // 0x30
    CVector2D bounds_max = {-3.40282347e+38f, -3.40282347e+38f};  // 0x38
    u32 state = 0;                                                // 0x40

    UnkPolygon_l2919d4() { fn_7100119f98(reinterpret_cast<UnkTileOutline*>(this), true); }
    ~UnkPolygon_l2919d4() { vertices.Free(); }

    // An open polygon has one segment fewer than it has vertices.
    u32 SegmentCount() const { return vertices.count - (!closed && vertices.count != 0); }

    // The segment from vertex i to the next one, the last wrapping round to the first.
    UnkSegment2D Segment(u32 i) const {
        const UnkVec3_71003e6530* from = &vertices.data[i];
        const UnkVec3_71003e6530* to = i == vertices.count - 1 ? &vertices.data[0] : &vertices.data[i + 1];
        return UnkSegment2D(reinterpret_cast<const CVector2D&>(*from), reinterpret_cast<const CVector2D&>(*to));
    }

    void AddPoint(const CVector2D& p) {
        UnkVec3_71003e6530 point = {p.x, p.y, 0.0f};
        fn_7100118b94(this, &point);
    }
    void AddPoint(f32 x, f32 y) {
        UnkVec3_71003e6530 point = {x, y, 0.0f};
        fn_7100118b94(this, &point);
    }
};
static_assert(sizeof(UnkPolygon_l2919d4) == 0x48, "UnkPolygon_l2919d4 layout");

// Copies a polygon into new storage: the vertices out of line, the bounds left empty.
static inline void CopyPolygon(UnkPolygon_l2919d4* out, const UnkPolygon_l2919d4& other) {
    fn_710011d8b4(reinterpret_cast<UnkPart0*>(&out->vertices), reinterpret_cast<const UnkPart0*>(&other.vertices));
    out->field_0x28 = other.field_0x28;
    out->closed = other.closed;
    out->dirty = true;
    out->bounds_min = {3.40282347e+38f, 3.40282347e+38f};
    out->bounds_max = {-3.40282347e+38f, -3.40282347e+38f};
    out->state = other.state;
}

struct UnkPolygonArray_l2919d4 {
    UnkPolygon_l2919d4* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    // Out of line: grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");

    void PushBack(const UnkPolygon_l2919d4& value) {
        u32 n = count;
        u32 cap = capacity;
        u32 new_capacity = cap;
        if (cap <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        // A capacity that cannot grow hangs, as in the original.
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        CopyPolygon(&data[count], value);
        ++count;
    }

    const UnkPolygon_l2919d4* begin() const { return data; }
    const UnkPolygon_l2919d4* end() const { return data + count; }
};

struct UnkOutlines_l2919d4 {
    UnkPolygonArray_l2919d4 polygons;
    u8 pad_0x28[0x38 - 0x28];
    bool changed;  // 0x38

    void Add(const UnkPolygon_l2919d4& polygon) {
        polygons.PushBack(polygon);
        changed = true;
    }
};

// What a collider's shape is: its kind (16: polygons, 4: a box) and its polygons.
struct UnkShapeData_l2919d4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();
    u8 pad_0x8[0xa0];
    UnkPolygon_l2919d4* polygons;  // 0xa8
    u32 polygon_count;             // 0xb0
};
static_assert(__builtin_offsetof(UnkShapeData_l2919d4, polygons) == 0xa8, "UnkShapeData_l2919d4 layout");

struct UnkBounds_l2919d4 {
    CVector2D min;
    CVector2D max;
};

struct UnkCollider_l2919d4 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkBounds_l2919d4 bounds;  // 0x40
    u8 pad_0x50[0x10];
    bool bounds_stale;  // 0x60
    u8 pad_0x61[0xf7];
    UnkShapeData_l2919d4* shape;  // 0x158

    void UpdateBounds() { reinterpret_cast<void (*)(UnkCollider_l2919d4*)>(vtable[0x98 / 8])(this); }
    const UnkBounds_l2919d4& Bounds() {
        if (bounds_stale)
            UpdateBounds();
        return bounds;
    }
};
static_assert(__builtin_offsetof(UnkCollider_l2919d4, shape) == 0x158, "UnkCollider_l2919d4 layout");

// One of an item's sets of colliders.
struct UnkColliderSet_l2919d4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual UnkCollider_l2919d4* GetCollider(u32 index);
    virtual void vf_0x20();
    virtual UnkVec2Result GetOffset();
    virtual f32 GetHeight();
    u8 pad_0x8[0x40];
    u32 side;   // 0x48, the way the item has to face: 1 and 2, any for the rest
    u32 count;  // 0x4c
};
static_assert(__builtin_offsetof(UnkColliderSet_l2919d4, count) == 0x4c, "UnkColliderSet_l2919d4 layout");

struct UnkItemOwner_l2919d4 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
};

struct UnkItem_l2919d4 {
    u8 pad_0x0[0x18];
    UnkItemOwner_l2919d4* owner;  // 0x18
    u8 pad_0x20[0x130];
    u32 set_count;  // 0x150

    UnkColliderSet_l2919d4* Set(u32 index) {
        return reinterpret_cast<UnkColliderSet_l2919d4*>(
            fn_71009c0bbc(reinterpret_cast<UnkWaterPlatformNavItem_laa55a4*>(this), index));
    }
};
static_assert(__builtin_offsetof(UnkItem_l2919d4, set_count) == 0x150, "UnkItem_l2919d4 layout");

struct UnkItemEntry_l2919d4 {
    u8 pad_0x0[0x10];
    UnkItem_l2919d4* item;
};

struct UnkItemList_l2919d4 {
    UnkItemEntry_l2919d4** data;
    u32 count;

    UnkItemEntry_l2919d4** begin() const { return data; }
    UnkItemEntry_l2919d4** end() const { return data + count; }
};

struct UnkCutEnd_l2919d4 {
    void* object = nullptr;
    u32 field_0x8 = 0;
    CVector2D point;

    explicit UnkCutEnd_l2919d4(const CVector2D& at) : point(at) {}
};

struct UnkCutNode_l2919d4 {
    UnkCutEnd_l2919d4 from;
    UnkCutEnd_l2919d4 to;      // 0x18
    UnkCutNode_l2919d4* next;  // 0x30

    explicit UnkCutNode_l2919d4(const CVector2D& at) : from(at), to(at), next(nullptr) {}
};
static_assert(sizeof(UnkCutNode_l2919d4) == 0x38, "UnkCutNode_l2919d4 layout");

// The points to cut at.
struct UnkCuts_l2919d4 : base::UnkVtableList<UnkCutNode_l2919d4> {
    UnkCuts_l2919d4() {
        vtable = g_unk_7101a20ff0 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkCuts_l2919d4() {
        vtable = g_unk_7101a20ff0 + 0x10;
        base::IAllocator* owner = allocator;
        for (UnkCutNode_l2919d4* node = head; node;) {
            UnkCutNode_l2919d4* next = node->next;
            owner->Free(node);
            node = next;
        }
    }

    void Add(CVector2D at) {
        auto* node = static_cast<UnkCutNode_l2919d4*>(allocator->Allocate(sizeof(UnkCutNode_l2919d4), 8, flags));
        if (!node)
            return;
        new (node) UnkCutNode_l2919d4(at);
        PushBack(node);
    }
};

inline const CVector2D& XY_l2919d4(const UnkVec2Result& v) { return reinterpret_cast<const CVector2D&>(v); }
inline const CVector2D& XY_l2919d4(const UnkVec3_71003e6530& v) { return reinterpret_cast<const CVector2D&>(v); }

inline CVector2D Add(CVector2D a, CVector2D b) { return CVector2D{a.x + b.x, a.y + b.y}; }
inline CVector2D Sub(CVector2D a, CVector2D b) { return CVector2D{a.x - b.x, a.y - b.y}; }

static inline s32 Sign(f32 value) { return (value > 0.0f) - (value < 0.0f); }

// `value` rounded to the nearest step of the grid.
static inline f32 Snap_l2919d4(f32 value) {
    f32 size = fabsf(value);
    f32 below = g_unk_7101648c88 * static_cast<f32>(static_cast<s32>(size / g_unk_7101648c88));
    f32 nearest = size - below > g_unk_7101648c88 * 0.5f ? g_unk_7101648c88 + below : below;
    return nearest * static_cast<f32>(Sign(value));
}

inline CVector2D Snap_l2919d4(const CVector2D& p) { return CVector2D{Snap_l2919d4(p.x), Snap_l2919d4(p.y)}; }

static inline bool Near(f32 a, f32 b) { return a - 0.001f <= b && a + 0.001f >= b; }

// Whether the transform faces away from the direction (its third column, projected).
static inline bool FacesAway(const Matrix44* transform, f32 x, f32 y) {
    const Matrix44& matrix = fn_710002614c(transform);
    f32 axis_x = matrix.m[2];
    f32 axis_y = matrix.m[6];
    f32 axis_z = matrix.m[10];
    CVector3D axis = {axis_x, axis_y, axis_z};
    CVector2D facing;
    fn_710007b430(&facing, &axis);
    return facing.x * x + facing.y * y < 0.0f;
}

// A collider's translation, projected.
static inline void GetPosition(UnkCollider_l2919d4* collider, CVector2D* out) {
    Matrix44 matrix = fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));
    CVector3D translation = {matrix.m[3], matrix.m[7], matrix.m[11]};
    fn_710007b430(out, &translation);
}

// Whether a side's normal points straight along y.
static inline bool PointsAlongY(const UnkVec2Result& normal, f32 y) { return Near(normal.x, 0.0f) && Near(normal.y, y); }

// Adds a point of the grid unless it is the outline's last one.
static inline void AddNewPoint(UnkPolygon_l2919d4* outline, const CVector2D& p) {
    if (outline->vertices.count == 0) {
        outline->AddPoint(p);
    } else {
        const UnkVec3_71003e6530& last = outline->vertices.data[outline->vertices.count - 1];
        if (!(Near(p.x, last.x) && Near(p.y, last.y)))
            outline->AddPoint(p);
    }
}

// NON_MATCHING(minor): two selects one place apart; a count is loaded one instruction earlier, twice.
s32 fn_71002919d4(UnkNavGenerator_ovb0229* self, const UnkPolygonArray_l2919d4* polygons, UnkPart_l291390* out) {
    UnkPart_l291390 part;
    UnkOutlines_l2919d4* outlines = reinterpret_cast<UnkOutlines_l2919d4*>(&part);
    UnkGroups_l2919d4 groups;
    fn_7100292e20(UnkNoArg(), reinterpret_cast<UnkKeyList_l292e20*>(&groups));

    for (UnkGroupNode_l2919d4* node = groups.head; node; node = node->next) {
        UnkTileGroup_l2919d4* group = node->group;
        u32 count = group->tile_count;
        for (u32 i = 0; i < count; ++i) {
            UnkEntryInfo* tile = fn_7100ca1ea8(group, i);
            base::FixedVector<UnkEdge_l2919d4, 4> edges;
            fn_7100ca2ec4(reinterpret_cast<UnkQueryObj*>(tile), reinterpret_cast<UnkTileEdges*>(&edges));
            UnkPolygon_l2919d4 outline;
            const UnkEdge_l2919d4& left = edges.At(3);
            outline.AddPoint(Snap_l2919d4(left.x1), Snap_l2919d4(left.y1));
            const UnkEdge_l2919d4& bottom = edges.At(2);
            outline.AddPoint(Snap_l2919d4(bottom.x1), Snap_l2919d4(bottom.y1));
            const UnkEdge_l2919d4& right = edges.At(1);
            outline.AddPoint(Snap_l2919d4(right.x1), Snap_l2919d4(right.y1));
            const UnkEdge_l2919d4& top = edges.At(0);
            outline.AddPoint(Snap_l2919d4(top.x1), Snap_l2919d4(top.y1));
            outlines->Add(outline);
        }
    }

    for (UnkItemEntry_l2919d4* entry : *reinterpret_cast<const UnkItemList_l2919d4*>(fn_71009c0ba4())) {
        UnkItem_l2919d4* item = entry->item;
        const Matrix44* transform = &item->owner->transform;
        for (u32 s = 0; s < item->set_count; ++s) {
            UnkColliderSet_l2919d4* set = item->Set(s);
            if (!set || set->count == 0)
                continue;
            switch (set->side) {
            case 1:
                if (FacesAway(transform, -1.0f, 0.0f))
                    continue;
                break;
            case 2:
                if (FacesAway(transform, 1.0f, 0.0f))
                    continue;
                break;
            }
            for (u32 c = 0; c < set->count; ++c) {
                UnkCollider_l2919d4* collider = set->GetCollider(c);
                UnkPolygon_l2919d4 outline;
                UnkVec2Result offset = set->GetOffset();
                f32 height = set->GetHeight();
                if (collider) {
                    const UnkBounds_l2919d4& bounds = collider->Bounds();
                    CVector2D extent = Sub(bounds.max, bounds.min);
                    if (!Near(extent.x, 0.0f) && !Near(extent.y, 0.0f)) {
                        UnkShapeData_l2919d4* shape = collider->shape;
                        if (shape && shape->GetKind() == 16 && shape->polygon_count == 1) {
                            CVector2D position;
                            GetPosition(collider, &position);
                            const UnkPolygon_l2919d4* polygon = shape->polygons;
                            // A closing vertex on the first one counts once.
                            u32 count = polygon->vertices.count;
                            if (count != 0) {
                                const UnkVec3_71003e6530& first = polygon->vertices.data[0];
                                const UnkVec3_71003e6530& last = polygon->vertices.data[count - 1];
                                if (Near(first.x, last.x) && Near(first.y, last.y))
                                    --count;
                            }
                            // The outline runs the same way round whichever way the polygon does; the
                            // vertices of its top sides are raised.
                            if (fn_71009c5c5c(reinterpret_cast<char*>(set), c)) {
                                for (u32 v = 0; v < count; ++v) {
                                    const UnkVec3_71003e6530& vertex = polygon->vertices.data[v];
                                    CVector2D point = Add(Add(XY_l2919d4(vertex), position), XY_l2919d4(offset));
                                    if (height != 0.0f) {
                                        UnkSegment2D next = polygon->Segment(v);
                                        UnkSegment2D previous =
                                            polygon->Segment(v == 0 ? polygon->SegmentCount() - 1 : v - 1);
                                        if (PointsAlongY(fn_7100125e78(&next), -1.0f) ||
                                            PointsAlongY(fn_7100125e78(&previous), -1.0f))
                                            point.y += height;
                                    }
                                    AddNewPoint(&outline, Snap_l2919d4(point));
                                }
                            } else {
                                for (u32 v = count - 1; v < count; --v) {
                                    const UnkVec3_71003e6530& vertex = polygon->vertices.data[v];
                                    CVector2D point = Add(Add(XY_l2919d4(vertex), position), XY_l2919d4(offset));
                                    if (height != 0.0f) {
                                        UnkSegment2D next = polygon->Segment(v);
                                        UnkSegment2D previous =
                                            polygon->Segment(v == 0 ? polygon->SegmentCount() - 1 : v - 1);
                                        if (PointsAlongY(fn_7100125e78(&next), 1.0f) ||
                                            PointsAlongY(fn_7100125e78(&previous), 1.0f))
                                            point.y += height;
                                    }
                                    AddNewPoint(&outline, Snap_l2919d4(point));
                                }
                            }
                        } else if (collider->shape && collider->shape->GetKind() == 4) {
                            const UnkBounds_l2919d4& box = collider->Bounds();
                            outline.AddPoint(Snap_l2919d4(Add(Add(box.max, XY_l2919d4(offset)), CVector2D{0.0f, height})));
                            outline.AddPoint(Snap_l2919d4(Add(Add(CVector2D{box.min.x, box.max.y}, XY_l2919d4(offset)), CVector2D{0.0f, height})));
                            outline.AddPoint(Snap_l2919d4(Add(box.min, XY_l2919d4(offset))));
                            outline.AddPoint(Snap_l2919d4(Add(CVector2D{box.max.x, box.min.y}, XY_l2919d4(offset))));
                        }
                    }
                }
                if (outline.SegmentCount() != 0)
                    outlines->Add(outline);
            }
        }
    }

    UnkCollisionObject* made;
    fn_71002916e8(self, reinterpret_cast<u8*>(&part), reinterpret_cast<u8*>(&made), CStrId("ItemsTmpCollider", true),
                  -1.0f);
    UnkCollisionObject* object = made;
    if (object) {
        UnkCuts_l2919d4 cuts;
        for (const UnkPolygon_l2919d4& polygon : *polygons) {
            for (u32 i = 0; i < polygon.SegmentCount(); ++i) {
                UnkSegment2D segment = polygon.Segment(i);
                cuts.Add(segment.start);
            }
        }
        fn_710028f954(UnkNoArg(), object, reinterpret_cast<base::UnkVtableList<UnkNode30_l291390>*>(&cuts), out, nullptr);
    }
    return 0;
}
