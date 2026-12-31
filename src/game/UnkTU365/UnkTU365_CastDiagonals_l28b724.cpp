// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): the "GenerateVerticalAndHorizontalDiagonals" pass: from
// each vertex of the collider's outlines casts a segment along every axis direction that points into the corner there,
// and lists a cut from the vertex to where the segment ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/malloc.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkListA_l291390;
struct UnkTree_c96c;

// The directions (1, 0), (-1, 0), (0, 1) and (0, -1).
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101648cbc;
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101648cc4;
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101648ccc;
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101648cd4;

// Whether `p` points into the corner between two segments (src/game/malloc/malloc_geom_ovb0042.cpp).
bool fn_71001269ac(const UnkSegment2D* a, const UnkSegment2D* b, const CVector2D* p);
void fn_7100d5c96c(UnkTree_c96c* self, const CStrId* id, u32 mask);

struct UnkHitRef_l28b724 {
    base::RefCounted* ptr;

    UnkHitRef_l28b724() : ptr(nullptr) {}
    ~UnkHitRef_l28b724() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l28b724 : CVector3D {
    UnkHitVec_l28b724() : CVector3D{0.0f, 0.0f, 0.0f} {}
};

struct UnkCollisionHit_l28b724 {
    UnkHitRef_l28b724 object;
    UnkHitRef_l28b724 field_0x8;
    s32 id;
    UnkHitVec_l28b724 point;
    UnkHitVec_l28b724 field_0x20;
    UnkHitVec_l28b724 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l28b724() : id(-1), field_0x38(0), flags(0), field_0x40(0) {}

    // The outline edge hit, the low half of the id.
    u32 Edge() const { return static_cast<u16>(id); }
};

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentHitQuery_l28b724 {
    void** vtable;
    UnkCollisionHit_l28b724 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l28b724(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l28b724() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkHitSegment_l28b724 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l28b724(const CVector2D& s, const CVector2D& e) : start(s), end(e), delta(e - s) {}
};

// The x and y of a 3D point (fn_710007b430 builds it in place).
struct UnkFlatPoint_l28b724 : CVector2D {
    explicit UnkFlatPoint_l28b724(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The collider's shape: its outlines when its type is 0x10.
struct UnkOutlineShape_l28b724 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetType();

    u8 pad_0x8[0xa0];
    base::global::CRntVector<UnkPolygon2D> outlines;  // 0xa8
};
static_assert(__builtin_offsetof(UnkOutlineShape_l28b724, outlines) == 0xa8, "layout");

struct UnkOutlineCollider_l28b724 {
    u8 pad_0x0[0x158];
    UnkOutlineShape_l28b724* shape;  // 0x158
};

// A point that copies itself component by component.
struct UnkPoint_l28ce1c {
    f32 x;
    f32 y;

    UnkPoint_l28ce1c(const CVector2D& o) : x(o.x), y(o.y) {}
    UnkPoint_l28ce1c(const UnkPoint_l28ce1c& o) : x(o.x), y(o.y) {}
    operator const CVector2D&() const { return reinterpret_cast<const CVector2D&>(*this); }
};

// One end of an edge: the polygon edge it lies on (none: index 0xffff), and its point.
struct UnkEdgeEnd_l28ce1c {
    void* polygon;         // 0x0
    u32 index;             // 0x8
    UnkPoint_l28ce1c pos;  // 0xc

    UnkEdgeEnd_l28ce1c(const CVector2D& p) : polygon(nullptr), index(0xffff), pos(p) {}
    UnkEdgeEnd_l28ce1c(void* o, u32 i, const CVector2D& p) : polygon(o), index(i), pos(p) {}
};

struct UnkEdge_l28ce1c {
    UnkEdgeEnd_l28ce1c start;  // 0x0
    UnkEdgeEnd_l28ce1c end;    // 0x18

    UnkEdge_l28ce1c(void* pa, u32 ia, const CVector2D& a, void* pb, u32 ib, const CVector2D& b)
        : start(pa, ia, a), end(pb, ib, b) {}
    UnkEdge_l28ce1c(const UnkEdgeEnd_l28ce1c& s, const UnkEdgeEnd_l28ce1c& e) : start(s), end(e) {}
};
static_assert(sizeof(UnkEdge_l28ce1c) == 0x30, "UnkEdge_l28ce1c layout");

struct UnkEdgeList_l28ce1c;
void fn_710028ce1c(UnkNoArg, const UnkEdge_l28ce1c* edge, UnkEdgeList_l28ce1c* list);

static inline UnkManager_7100863a8c* Manager_l28b724() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

// A 2D point as a 3D one, at depth zero.
struct UnkRaisedPoint_l28b724 : CVector3D {
    explicit UnkRaisedPoint_l28b724(const CVector2D& p) {
        x = p.x;
        y = p.y;
        z = 0.0f;
    }
};

inline const CVector2D& XY_l28b724(const CVector3D& v) { return reinterpret_cast<const CVector2D&>(v); }

static inline bool Near_l28b724(f32 a, f32 b, f32 tolerance) { return a - tolerance <= b && a + tolerance >= b; }

inline bool Near_l28b724(const CVector2D& a, const CVector2D& b, f32 tolerance) {
    return Near_l28b724(a.x, b.x, tolerance) && Near_l28b724(a.y, b.y, tolerance);
}

// The points' compare, within the common tolerance.
static inline bool Equal_l28b724(const CVector2D& a, const CVector2D& b) {
    return a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x && a.y - g_unk_7101647774 <= b.y &&
           a.y + g_unk_7101647774 >= b.y;
}

static inline const CVector2D* Find_l28b724(const CRntVector<CVector2D>& points, const CVector2D& point) {
    for (u32 i = 0; i < points.count; ++i) {
        if (Equal_l28b724(points.data[i], point))
            return &points.data[i];
    }
    return &points.data[points.count];
}

// The edges next to edge i, round the outline.
inline u32 Previous_l28b724(const UnkPolygon2D* p, u32 i) { return i == 0 ? polygon_edges::EdgeCount(p) - 1 : i - 1; }
inline u32 Next_l28b724(const UnkPolygon2D* p, u32 i) { return i == polygon_edges::EdgeCount(p) - 1 ? 0 : i + 1; }

// The outline and the edge a hit names.
inline UnkPolygon2D* HitOutline_l28b724(CRntVector<UnkPolygon2D>& outlines, const UnkCollisionHit_l28b724& hit,
                                        u32& edge) {
    UnkPolygon2D* outline = reinterpret_cast<UnkPolygon2D*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(&outlines), hit.id));
    edge = hit.Edge();
    return outline;
}

void fn_710028b724(UnkNavGenerator_ovb0229* self, UnkCollisionObject* entry, UnkListA_l291390* list, void* extra,
                   f32 value) {
    // With `extra`, only the vertices it lists.
    auto* only = static_cast<const CRntVector<CVector2D>*>(extra);
    CStrId name("GenerateVerticalAndHorizontalDiagonals", true);
    UnkTracker_71008618cc* tracker = static_cast<UnkTracker_71008618cc*>(
        fn_7100d475ec(reinterpret_cast<UnkStruct_71007e44b8*>(Manager_l28b724()), &name, 0x200));
    fn_7100d5c96c(reinterpret_cast<UnkTree_c96c*>(tracker), &static_cast<const CStrId&>(CStrId("Layer", true)), 1);
    fn_7100d59994(tracker, reinterpret_cast<base::reflection::ReflectedObject*>(entry));
    UnkOutlineShape_l28b724* shape = reinterpret_cast<UnkOutlineCollider_l28b724*>(entry)->shape;
    if (shape && shape->GetType() == 0x10) {
        UnkTree* tree = reinterpret_cast<UnkTree*>(tracker);
        const f32 reach = value + 5.0f;
        CRntVector<UnkPolygon2D>& outlines = shape->outlines;
        for (UnkPolygon2D& outline : outlines) {
            for (u32 i = 0; i < polygon_edges::EdgeCount(&outline); ++i) {
                const UnkSegment2D edge = polygon_edges::EdgeAt(&outline, i);
                const UnkSegment2D before = polygon_edges::PrevEdge(&outline, i);
                const UnkRaisedPoint_l28b724 start(edge.start);
                if (only && only->count != 0 && Find_l28b724(*only, XY_l28b724(start)) == &only->data[only->count])
                    continue;
                const bool right = fn_71001269ac(&before, &edge, &g_unk_7101648cbc);
                const bool left = fn_71001269ac(&before, &edge, &g_unk_7101648cc4);
                const bool up = fn_71001269ac(&before, &edge, &g_unk_7101648ccc);
                const bool down = fn_71001269ac(&before, &edge, &g_unk_7101648cd4);
                if (right) {
                    const CVector2D direction = {1.0f, 0.0f};
                    UnkSegmentHitQuery_l28b724 query(start);
                    UnkHitSegment_l28b724 ray(XY_l28b724(start) + direction, XY_l28b724(start) + direction * reach);
                    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&ray), &query, 2)) {
                        UnkFlatPoint_l28b724 end(query.hit.point);
                        u32 index;
                        UnkPolygon2D* other = HitOutline_l28b724(outlines, query.hit, index);
                        const UnkSegment2D side = polygon_edges::EdgeAt(other, index);
                        // At a corner, slide back along the edges that lie on the ray towards the vertex.
                        if (Near_l28b724(side.start, end, 0.1f)) {
                            u32 next = Previous_l28b724(other, index);
                            UnkSegment2D along = polygon_edges::EdgeAt(other, next);
                            while (Near_l28b724(along.start.y, along.end.y, 1.0f) &&
                                   Near_l28b724(along.start.y, end.y, 1.0f) && along.start.x < end.x) {
                                end.x = along.start.x;
                                end.y = along.start.y;
                                index = next;
                                next = Previous_l28b724(other, index);
                                const UnkSegment2D step = polygon_edges::EdgeAt(other, next);
                                fn_7100125b44(&along, &step);
                            }
                        } else if (Near_l28b724(side.end, end, 0.1f)) {
                            u32 next = Next_l28b724(other, index);
                            UnkSegment2D along = polygon_edges::EdgeAt(other, next);
                            while (Near_l28b724(along.start.y, along.end.y, 1.0f) &&
                                   Near_l28b724(along.end.y, end.y, 1.0f) && along.end.x < end.x) {
                                end.x = along.end.x;
                                end.y = along.end.y;
                                index = next;
                                next = Next_l28b724(other, index);
                                const UnkSegment2D step = polygon_edges::EdgeAt(other, next);
                                fn_7100125b44(&along, &step);
                            }
                        }
                        const UnkEdge_l28ce1c cut(&outline, i, edge.start, other, index, end);
                        fn_710028ce1c(UnkNoArg(), &cut, reinterpret_cast<UnkEdgeList_l28ce1c*>(list));
                    }
                }
                if (left) {
                    const CVector2D direction = {-1.0f, 0.0f};
                    UnkSegmentHitQuery_l28b724 query(start);
                    UnkHitSegment_l28b724 ray(XY_l28b724(start) + direction, XY_l28b724(start) + direction * reach);
                    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&ray), &query, 2)) {
                        UnkFlatPoint_l28b724 end(query.hit.point);
                        u32 index;
                        UnkPolygon2D* other = HitOutline_l28b724(outlines, query.hit, index);
                        const UnkSegment2D side = polygon_edges::EdgeAt(other, index);
                        // At a corner, slide back along the edges that lie on the ray towards the vertex.
                        if (Near_l28b724(side.start, end, 0.1f)) {
                            u32 next = Previous_l28b724(other, index);
                            UnkSegment2D along = polygon_edges::EdgeAt(other, next);
                            while (Near_l28b724(along.start.y, along.end.y, 1.0f) &&
                                   Near_l28b724(along.start.y, end.y, 1.0f) && along.start.x > end.x) {
                                end.x = along.start.x;
                                end.y = along.start.y;
                                index = next;
                                next = Previous_l28b724(other, index);
                                const UnkSegment2D step = polygon_edges::EdgeAt(other, next);
                                fn_7100125b44(&along, &step);
                            }
                        } else if (Near_l28b724(side.end, end, 0.1f)) {
                            u32 next = Next_l28b724(other, index);
                            UnkSegment2D along = polygon_edges::EdgeAt(other, next);
                            while (Near_l28b724(along.start.y, along.end.y, 1.0f) &&
                                   Near_l28b724(along.end.y, end.y, 1.0f) && along.end.x > end.x) {
                                end.x = along.end.x;
                                end.y = along.end.y;
                                index = next;
                                next = Next_l28b724(other, index);
                                const UnkSegment2D step = polygon_edges::EdgeAt(other, next);
                                fn_7100125b44(&along, &step);
                            }
                        }
                        const UnkEdge_l28ce1c cut(&outline, i, edge.start, other, index, end);
                        fn_710028ce1c(UnkNoArg(), &cut, reinterpret_cast<UnkEdgeList_l28ce1c*>(list));
                    }
                }
                if (up) {
                    const CVector2D direction = {0.0f, 1.0f};
                    UnkSegmentHitQuery_l28b724 query(start);
                    UnkHitSegment_l28b724 ray(XY_l28b724(start) + direction, XY_l28b724(start) + direction * reach);
                    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&ray), &query, 2)) {
                        UnkFlatPoint_l28b724 end(query.hit.point);
                        u32 index;
                        UnkPolygon2D* other = HitOutline_l28b724(outlines, query.hit, index);
                        const UnkSegment2D side = polygon_edges::EdgeAt(other, index);
                        // At a corner, slide back along the edges that lie on the ray towards the vertex.
                        if (Near_l28b724(side.start, end, 0.1f)) {
                            u32 next = Previous_l28b724(other, index);
                            UnkSegment2D along = polygon_edges::EdgeAt(other, next);
                            while (Near_l28b724(along.start.x, along.end.x, 1.0f) &&
                                   Near_l28b724(along.start.x, end.x, 1.0f) && along.start.y < end.y) {
                                end.x = along.start.x;
                                end.y = along.start.y;
                                index = next;
                                next = Previous_l28b724(other, index);
                                const UnkSegment2D step = polygon_edges::EdgeAt(other, next);
                                fn_7100125b44(&along, &step);
                            }
                        } else if (Near_l28b724(side.end, end, 0.1f)) {
                            u32 next = Next_l28b724(other, index);
                            UnkSegment2D along = polygon_edges::EdgeAt(other, next);
                            while (Near_l28b724(along.start.x, along.end.x, 1.0f) &&
                                   Near_l28b724(along.end.x, end.x, 1.0f) && along.end.y < end.y) {
                                end.x = along.end.x;
                                end.y = along.end.y;
                                index = next;
                                next = Next_l28b724(other, index);
                                const UnkSegment2D step = polygon_edges::EdgeAt(other, next);
                                fn_7100125b44(&along, &step);
                            }
                        }
                        const UnkEdge_l28ce1c cut(&outline, i, edge.start, other, index, end);
                        fn_710028ce1c(UnkNoArg(), &cut, reinterpret_cast<UnkEdgeList_l28ce1c*>(list));
                    }
                }
                if (down) {
                    const CVector2D direction = {0.0f, -1.0f};
                    UnkSegmentHitQuery_l28b724 query(start);
                    UnkHitSegment_l28b724 ray(XY_l28b724(start) + direction, XY_l28b724(start) + direction * reach);
                    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&ray), &query, 2)) {
                        UnkFlatPoint_l28b724 end(query.hit.point);
                        u32 index;
                        UnkPolygon2D* other = HitOutline_l28b724(outlines, query.hit, index);
                        const UnkSegment2D side = polygon_edges::EdgeAt(other, index);
                        // At a corner, slide back along the edges that lie on the ray towards the vertex.
                        if (Near_l28b724(side.start, end, 0.1f)) {
                            u32 next = Previous_l28b724(other, index);
                            UnkSegment2D along = polygon_edges::EdgeAt(other, next);
                            while (Near_l28b724(along.start.x, along.end.x, 1.0f) &&
                                   Near_l28b724(along.start.x, end.x, 1.0f) && along.start.y > end.y) {
                                end.x = along.start.x;
                                end.y = along.start.y;
                                index = next;
                                next = Previous_l28b724(other, index);
                                const UnkSegment2D step = polygon_edges::EdgeAt(other, next);
                                fn_7100125b44(&along, &step);
                            }
                        } else if (Near_l28b724(side.end, end, 0.1f)) {
                            u32 next = Next_l28b724(other, index);
                            UnkSegment2D along = polygon_edges::EdgeAt(other, next);
                            while (Near_l28b724(along.start.x, along.end.x, 1.0f) &&
                                   Near_l28b724(along.end.x, end.x, 1.0f) && along.end.y > end.y) {
                                end.x = along.end.x;
                                end.y = along.end.y;
                                index = next;
                                next = Next_l28b724(other, index);
                                const UnkSegment2D step = polygon_edges::EdgeAt(other, next);
                                fn_7100125b44(&along, &step);
                            }
                        }
                        const UnkEdge_l28ce1c cut(&outline, i, edge.start, other, index, end);
                        fn_710028ce1c(UnkNoArg(), &cut, reinterpret_cast<UnkEdgeList_l28ce1c*>(list));
                    }
                }
            }
        }
    }
    fn_7100d476e4(Manager_l28b724(), &name);
}
