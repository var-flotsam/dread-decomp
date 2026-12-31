// Unit 365 (navmesh::CNavMeshGenerator): outlines every breakable tile and every navigation item's collider on
// the grid, builds one collision object from the outlines and cuts it along the given polygons' segments into
// `out`; and the function that splits a collision object's outlines where the segments touch or cross them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cmath>
#include <new>

#include "base/FixedVector.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "game/CBreakableTileGroup.h"
#include "game/CNavMeshItemComponent.h"
#include "game/logic/collision/CCollider.h"
#include "game/malloc.h"
#include "game/UnkContact2D.h"
#include "game/UnkPolygonArray_710028f12c.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

// A point as fn_7100118b94 takes it.
struct UnkVec3_71003e6530 {
    f32 x;
    f32 y;
    f32 z;
};

extern const f32 g_unk_7101648c88;  // the size of a grid cell

static inline const CVector2D& XY(const CVector3D& p) { return reinterpret_cast<const CVector2D&>(p); }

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
        // A capacity that cannot grow hangs, as in the original.
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        UnkSplitPoint_l28f954* p;
        if (cap >= new_capacity) {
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
    CVector3D a;  // 0xc
    u8 pad_0x18[0xc];
    CVector3D b;                  // 0x24
    UnkSourceEdge_l28f954* next;  // 0x30
};

struct UnkShape_l28f954 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
    u8 pad_0x8[0xa0];
    UnkPolygon_710028f12c* outlines;  // 0xa8
    u32 outline_count;                // 0xb0
};

struct UnkSource_l28f954 {
    u8 pad_0x0[0x158];
    UnkShape_l28f954* shape;
};

static inline bool NearEps(f32 a, f32 b) {
    return (a - g_unk_7101647774 <= b) & (g_unk_7101647774 + a >= b);
}

static inline bool NearEps(const CVector2D& a, const CVector2D& b) { return NearEps(a.x, b.x) && NearEps(a.y, b.y); }

// Whether `a` lies within 1 of `b`.
static inline bool Near1(f32 a, f32 b) { return a - 1.0f <= b && a + 1.0f >= b; }

inline bool Near1_l28f954(const CVector2D& a, const CVector2D& b) {
    return Near1(a.x, b.x) && Near1(a.y, b.y);
}

static inline bool Far1(const CVector2D& a, const CVector2D& b) { return !Near1(a.x, b.x) || !Near1(a.y, b.y); }

static inline f32 DistSq(const CVector2D& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

// `v` rounded to the nearest multiple of the grid.
static inline f32 Snap(f32 v) {
    f32 size = __builtin_fabsf(v);
    f32 below = g_unk_7101648c88 * (f32)(s32)(size / g_unk_7101648c88);
    f32 nearest = size - below > g_unk_7101648c88 * 0.5f ? g_unk_7101648c88 + below : below;
    return nearest * (f32)((v > 0.0f) - (v < 0.0f));
}

static inline CVector2D SnapPoint(const CVector2D& p) { return CVector2D{Snap(p.x), Snap(p.y)}; }

// Edge i of the outline, back to the first point from the last one.
static inline UnkSegment2D EdgeAt(const UnkPolygon_710028f12c* outline, u64 i) {
    const CVector3D* v = outline->vertices.data;
    return UnkSegment2D(XY(v[i]), XY(i == outline->vertices.count - 1 ? v[0] : v[i + 1]));
}

// Whether edge i is the outline's last one.
static inline bool IsLastEdge(const UnkPolygon_710028f12c* outline, u64 i) {
    return outline->vertices.count > 1 && i == outline->vertices.count - !outline->closed - 1;
}

static inline const CVector2D& PointAt(UnkPolygon_710028f12c* outline, u32 i) {
    return *static_cast<const CVector2D*>(fn_7100118950(reinterpret_cast<UnkPointSet_b61*>(outline), i));
}

static inline void AddPoint(UnkPolygon_710028f12c* outline, const CVector2D& p) {
    outline->AddVertex({p.x, p.y, 0.0f});
}

inline bool BoundsContain_l28f954(const UnkPolygon_710028f12c* outline, const CVector2D& p) {
    return p.x >= outline->bounds_min.x && p.x <= outline->bounds_max.x && p.y >= outline->bounds_min.y &&
           p.y <= outline->bounds_max.y;
}

struct UnkPointNode_l28f954 {
    CVector2D value;
    UnkPointNode_l28f954* next;  // 0x8
};

// The points on one edge, ordered from its start to its end.
struct UnkPointList_l28f954 : base::UnkVtableList<UnkPointNode_l28f954> {
    using Node = UnkPointNode_l28f954;

    UnkPointList_l28f954() {
        vtable = g_unk_7101a21030 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkPointList_l28f954() {
        vtable = g_unk_7101a21030 + 2;
        Clear();
    }

    // Whether the list has a point that equals p within a small tolerance.
    bool Contains(const CVector2D& p) const {
        for (Node* node = head; node; node = node->next)
            if (NearEps(node->value, p))
                return true;
        return false;
    }

    // The index of that point; -1 when there is none.
    s32 Find(const CVector2D& p) const {
        u32 i = 0;
        for (Node* node = head; node; node = node->next, ++i)
            if (NearEps(node->value, p))
                return static_cast<s32>(i);
        return -1;
    }

    Node* NewNode(const CVector2D& p) {
        Node* node = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (node) {
            node->value.x = p.x;
            node->value.y = p.y;
            node->next = nullptr;
        }
        return node;
    }

    void Append(const CVector2D& p) {
        Node* node = NewNode(p);
        if (node)
            PushBack(node);
    }

    void Prepend(const CVector2D& p) {
        Node* node = NewNode(p);
        if (node)
            PushFront(node);
    }

    void InsertAfter(Node* prev, const CVector2D& p) {
        if (count == 0) {
            Append(p);
            return;
        }
        Node* node = NewNode(p);
        if (!node)
            return;
        Node* after = prev->next;
        prev->next = node;
        node->next = after;
        if (!after)
            tail = node;
        ++count;
    }

    void InsertBefore(Node* at, const CVector2D& p) {
        Node* prev = nullptr;
        for (Node* node = head; node; prev = node, node = node->next) {
            if (node == at) {
                if (prev)
                    InsertAfter(prev, p);
                else
                    Prepend(p);
                return;
            }
        }
    }
};

// Splits each outline's edges where the source edges touch or cross them, and keeps the refined outlines.
// Returns the number of edges gained.
s32 fn_710028f954(UnkNoArg, UnkCollisionObject* entry, base::UnkVtableList<UnkNode30_l291390>* edges,
                  UnkPart_l291390* part, void* extra) {
    UnkShape_l28f954* shape = reinterpret_cast<UnkSource_l28f954*>(entry)->shape;
    if (!shape || shape->vf_0x18() != 0x10)
        return 0;

    auto* out = reinterpret_cast<UnkPolygonArray_710028f12c*>(part);
    auto* points = static_cast<UnkSplitPoints_l28f954*>(extra);
    s32 added = 0;
    for (UnkPolygon_710028f12c *poly = shape->outlines, *end = poly + shape->outline_count; poly != end; ++poly) {
        UnkPolygon_710028f12c outline;
        if (poly->field_0x2d)
            fn_7100119b88(reinterpret_cast<UnkPolygon2D*>(poly));

        for (u64 i = 0; i < poly->EdgeCount(); ++i) {
            UnkSegment2D seg = EdgeAt(poly, i);
            const CVector2D seg_end = seg.end;
            UnkPointList_l28f954 list;

            for (auto* e = reinterpret_cast<UnkSourceEdge_l28f954*>(edges->head); e; e = e->next) {
                UnkSegment2D other(XY(e->a), XY(e->b));
                // A crossing is looked for only when neither end of the source edge splits this one.
                bool apart = true;
                if (BoundsContain_l28f954(poly, other.start) && !list.Contains(other.start) &&
                    !Near1_l28f954(seg.start, other.start) && !Near1_l28f954(seg.end, other.start) &&
                    fn_7100125c64(&seg, &other.start, false, 1.0f)) {
                    if (list.Find(other.start) < 0) {
                        if (points)
                            points->PushBack(other.start);
                        bool placed = false;
                        for (UnkPointNode_l28f954* at = list.head; !placed && at; at = at->next) {
                            if (DistSq(seg_end, other.start) > DistSq(seg_end, at->value)) {
                                list.InsertBefore(at, other.start);
                                placed = true;
                            }
                        }
                        if (!placed)
                            list.Append(other.start);
                    }
                    apart = false;
                }
                if (list.Contains(other.end)) {
                    if (!apart)
                        continue;
                } else if (!Near1_l28f954(seg.start, other.end) && !Near1_l28f954(seg.end, other.end) &&
                           fn_7100125c64(&seg, &other.end, false, 1.0f)) {
                    if (list.Find(other.end) < 0) {
                        if (points)
                            points->PushBack(other.end);
                        bool placed = false;
                        for (UnkPointNode_l28f954* at = list.head; !placed && at; at = at->next) {
                            if (DistSq(seg_end, other.end) > DistSq(seg_end, at->value)) {
                                list.InsertBefore(at, other.end);
                                placed = true;
                            }
                        }
                        if (!placed)
                            list.Append(other.end);
                    }
                    apart = false;
                }
                if (!apart)
                    continue;

                UnkContact2D hit = {};
                if (!fn_710012be70(&seg, &other, reinterpret_cast<UnkContact_710012be70*>(&hit), false, 0.0f))
                    continue;
                CVector2D crossing;
                fn_710007b430(&crossing, &hit.point);
                CVector2D snapped = SnapPoint(crossing);
                if (list.Find(snapped) < 0) {
                    if (points)
                        points->PushBack(snapped);
                    bool placed = false;
                    for (UnkPointNode_l28f954* at = list.head; !placed && at; at = at->next) {
                        if (DistSq(seg_end, snapped) > DistSq(seg_end, at->value)) {
                            list.InsertBefore(at, snapped);
                            placed = true;
                        }
                    }
                    if (!placed)
                        list.Append(snapped);
                }
            }

            if (list.Find(seg_end) < 0)
                list.Append(seg_end);

            for (UnkPointNode_l28f954* node = list.head; node; node = node->next) {
                const CVector2D& p = node->value;
                // The last edge's end is the first point again.
                if (IsLastEdge(poly, i) && outline.vertices.count != 0 && !node->next && !Far1(p, outline.Position(0)))
                    continue;
                if (outline.vertices.count >= 2) {
                    CVector2D last = PointAt(&outline, outline.vertices.count - 1);
                    CVector2D prev = PointAt(&outline, outline.vertices.count - 2);
                    if (Near1_l28f954(p, last) || Near1_l28f954(p, prev))
                        continue;
                    AddPoint(&outline, p);
                } else if (outline.vertices.count != 0) {
                    if (Near1_l28f954(p, PointAt(&outline, outline.vertices.count - 1)))
                        continue;
                    AddPoint(&outline, p);
                } else {
                    AddPoint(&outline, p);
                }
            }
        }

        outline.SetClosed();
        if (outline.EdgeCount() > 2) {
            out->Add(outline);
            s32 gained = outline.EdgeCount() - poly->EdgeCount();
            added += gained > 0 ? gained : 0;
        }
    }
    return added;
}

// Adds a point to the outline, its z zero.
static inline void AddPoint_l2919d4(UnkPolygon_710028f12c* outline, const CVector2D& p) {
    UnkVec3_71003e6530 point = {p.x, p.y, 0.0f};
    fn_7100118b94(outline, &point);
}

static inline void AddPoint_l2919d4(UnkPolygon_710028f12c* outline, f32 x, f32 y) {
    UnkVec3_71003e6530 point = {x, y, 0.0f};
    fn_7100118b94(outline, &point);
}

struct UnkQueryObj;
struct UnkTileEdges;
struct UnkNavRefreshList;
struct UnkWaterPlatformSource_laa55a4;
struct UnkWaterPlatformNavItem_laa55a4;
struct UnkKeyList_l292e20;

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

// What a collider's shape is: its kind (16: polygons, 4: a box) and its polygons.
struct UnkShapeData_l2919d4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();
    u8 pad_0x8[0xa0];
    UnkPolygon_710028f12c* polygons;  // 0xa8
    u32 polygon_count;                // 0xb0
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

inline CVector2D Add(CVector2D a, CVector2D b) { return CVector2D{a.x + b.x, a.y + b.y}; }
inline CVector2D Sub(CVector2D a, CVector2D b) { return CVector2D{a.x - b.x, a.y - b.y}; }

// Both coordinates rounded to the grid.
inline CVector2D Snap_l2919d4(const CVector2D& p) { return CVector2D{Snap(p.x), Snap(p.y)}; }

// Whether `a` lies within a thousandth of `b`.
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
static inline bool PointsAlongY(const UnkVec2Result& normal, f32 y) {
    return Near(normal.x, 0.0f) && Near(normal.y, y);
}

// Adds a point of the grid unless it is the outline's last one.
static inline void AddNewPoint(UnkPolygon_710028f12c* outline, const CVector2D& p) {
    if (outline->vertices.count == 0) {
        AddPoint_l2919d4(outline, p);
    } else {
        const CVector2D& last = outline->Position(outline->vertices.count - 1);
        if (!(Near(p.x, last.x) && Near(p.y, last.y)))
            AddPoint_l2919d4(outline, p);
    }
}

s32 fn_71002919d4(UnkNavGenerator_ovb0229* self, const UnkPolygonArray_710028f12c* polygons, UnkPart_l291390* out) {
    UnkPart_l291390 part;
    auto* outlines = reinterpret_cast<UnkPolygonArray_710028f12c*>(&part);
    UnkGroups_l2919d4 groups;
    fn_7100292e20(UnkNoArg(), reinterpret_cast<UnkKeyList_l292e20*>(&groups));

    for (UnkGroupNode_l2919d4* node = groups.head; node; node = node->next) {
        UnkTileGroup_l2919d4* group = node->group;
        u32 count = group->tile_count;
        for (u32 i = 0; i < count; ++i) {
            UnkEntryInfo* tile = fn_7100ca1ea8(group, i);
            base::FixedVector<UnkEdge_l2919d4, 4> edges;
            fn_7100ca2ec4(reinterpret_cast<UnkQueryObj*>(tile), reinterpret_cast<UnkTileEdges*>(&edges));
            UnkPolygon_710028f12c outline;
            outline.SetClosed();
            const UnkEdge_l2919d4& left = edges.At(3);
            AddPoint_l2919d4(&outline, Snap(left.x1), Snap(left.y1));
            const UnkEdge_l2919d4& bottom = edges.At(2);
            AddPoint_l2919d4(&outline, Snap(bottom.x1), Snap(bottom.y1));
            const UnkEdge_l2919d4& right = edges.At(1);
            AddPoint_l2919d4(&outline, Snap(right.x1), Snap(right.y1));
            const UnkEdge_l2919d4& top = edges.At(0);
            AddPoint_l2919d4(&outline, Snap(top.x1), Snap(top.y1));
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
                UnkPolygon_710028f12c outline;
                outline.SetClosed();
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
                            const UnkPolygon_710028f12c* polygon = shape->polygons;
                            // A closing vertex on the first one counts once.
                            u32 count = polygon->vertices.count;
                            if (count != 0) {
                                const CVector3D& first = polygon->vertices.data[0];
                                const CVector3D& last = polygon->vertices.data[count - 1];
                                if (Near(first.x, last.x) && Near(first.y, last.y))
                                    --count;
                            }
                            // The outline runs the same way round whichever way the polygon does; the
                            // vertices of its top sides are raised.
                            if (fn_71009c5c5c(reinterpret_cast<char*>(set), c)) {
                                for (u32 v = 0; v < count; ++v) {
                                    const CVector3D& vertex = polygon->vertices.data[v];
                                    CVector2D point = Add(Add(XY(vertex), position), XY_l2919d4(offset));
                                    if (height != 0.0f) {
                                        UnkSegment2D next = polygon->Edge(v);
                                        UnkSegment2D previous =
                                            polygon->Edge(v == 0 ? polygon->EdgeCount() - 1 : v - 1);
                                        if (PointsAlongY(fn_7100125e78(&next), -1.0f) ||
                                            PointsAlongY(fn_7100125e78(&previous), -1.0f))
                                            point.y += height;
                                    }
                                    AddNewPoint(&outline, Snap_l2919d4(point));
                                }
                            } else {
                                for (u32 v = count - 1; v < count; --v) {
                                    const CVector3D& vertex = polygon->vertices.data[v];
                                    CVector2D point = Add(Add(XY(vertex), position), XY_l2919d4(offset));
                                    if (height != 0.0f) {
                                        UnkSegment2D next = polygon->Edge(v);
                                        UnkSegment2D previous =
                                            polygon->Edge(v == 0 ? polygon->EdgeCount() - 1 : v - 1);
                                        if (PointsAlongY(fn_7100125e78(&next), 1.0f) ||
                                            PointsAlongY(fn_7100125e78(&previous), 1.0f))
                                            point.y += height;
                                    }
                                    AddNewPoint(&outline, Snap_l2919d4(point));
                                }
                            }
                        } else if (collider->shape && collider->shape->GetKind() == 4) {
                            const UnkBounds_l2919d4& box = collider->Bounds();
                            AddPoint_l2919d4(
                                &outline,
                                Snap_l2919d4(Add(Add(box.max, XY_l2919d4(offset)), CVector2D{0.0f, height})));
                            AddPoint_l2919d4(&outline,
                                             Snap_l2919d4(Add(Add(CVector2D{box.min.x, box.max.y}, XY_l2919d4(offset)),
                                                              CVector2D{0.0f, height})));
                            AddPoint_l2919d4(&outline, Snap_l2919d4(Add(box.min, XY_l2919d4(offset))));
                            AddPoint_l2919d4(&outline,
                                             Snap_l2919d4(Add(CVector2D{box.max.x, box.min.y}, XY_l2919d4(offset))));
                        }
                    }
                }
                if (outline.EdgeCount() != 0)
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
        for (const UnkPolygon_710028f12c *polygon = polygons->data, *end = polygons->data + polygons->count;
             polygon != end; ++polygon) {
            for (u32 i = 0; i < polygon->EdgeCount(); ++i) {
                UnkSegment2D segment = polygon->Edge(i);
                cuts.Add(segment.start);
            }
        }
        fn_710028f954(UnkNoArg(), object, reinterpret_cast<base::UnkVtableList<UnkNode30_l291390>*>(&cuts), out,
                      nullptr);
    }
    return 0;
}
