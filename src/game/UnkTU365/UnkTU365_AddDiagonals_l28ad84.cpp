// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): the "GenerateHoleDiagonals" pass: from every
// sharp corner of the collider's outlines, casts a segment along the normal of each edge that meets there
// and lists the corner with the outline point it reaches.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTree_c96c;
void fn_7100d5c96c(UnkTree_c96c* self, const CStrId* id, u32 mask);

struct UnkHitRef_l28ad84 {
    base::RefCounted* ptr;

    UnkHitRef_l28ad84() : ptr(nullptr) {}
    ~UnkHitRef_l28ad84() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l28ad84 : CVector3D {
    UnkHitVec_l28ad84() : CVector3D{0.0f, 0.0f, 0.0f} {}
};

struct UnkCollisionHit_l28ad84 {
    UnkHitRef_l28ad84 object;
    UnkHitRef_l28ad84 field_0x8;
    s32 id;
    UnkHitVec_l28ad84 point;
    UnkHitVec_l28ad84 field_0x20;
    UnkHitVec_l28ad84 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l28ad84() : id(-1), field_0x38(0), flags(0), field_0x40(0) {}

    // The outline edge hit, the low half of the id.
    u32 Edge() const { return static_cast<u16>(id); }
};

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentHitQuery_l28ad84 {
    void** vtable;
    UnkCollisionHit_l28ad84 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l28ad84(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l28ad84() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkHitSegment_l28ad84 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l28ad84(const CVector2D& s, const CVector2D& e) : start(s), end(e), delta(e - s) {}
};

// The x and y of a 3D point (fn_710007b430 builds it in place).
struct UnkFlatPoint_l28ad84 : CVector2D {
    explicit UnkFlatPoint_l28ad84(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The collider's shape: its outlines when its type is 0x10.
struct UnkOutlineShape_l28ad84 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetType();

    u8 pad_0x8[0xa0];
    base::global::CRntVector<UnkPolygon2D> outlines;  // 0xa8
};
static_assert(__builtin_offsetof(UnkOutlineShape_l28ad84, outlines) == 0xa8, "layout");

struct UnkOutlineCollider_l28ad84 {
    u8 pad_0x0[0x158];
    UnkOutlineShape_l28ad84* shape;  // 0x158
};

struct UnkDiagonalSettings_l28ad84 {
    u8 pad_0x0[0x44];
    f32 radius;  // 0x44
};

// A point on an outline: the outline, the edge it is on and the point.
struct UnkOutlinePoint_l28ad84 {
    const void* outline;
    u32 edge;
    CVector2D point;

    UnkOutlinePoint_l28ad84(const void* outline, u32 edge, const CVector2D& p) : outline(outline), edge(edge) {
        point.x = p.x;
        point.y = p.y;
    }
};
static_assert(sizeof(UnkOutlinePoint_l28ad84) == 0x18, "layout");

struct UnkDiagonal_l28ad84 {
    UnkOutlinePoint_l28ad84 from;
    UnkOutlinePoint_l28ad84 to;
};

struct UnkDiagonalNode_l28ad84 {
    UnkDiagonal_l28ad84 value;
    UnkDiagonalNode_l28ad84* next;  // 0x30

    explicit UnkDiagonalNode_l28ad84(const UnkDiagonal_l28ad84& v) : value(v), next(nullptr) {}
};
static_assert(sizeof(UnkDiagonalNode_l28ad84) == 0x38, "layout");

inline bool Within_l28ad84(f32 a, f32 b) {
    return a - 10.0f <= b && a + 10.0f >= b;
}
inline bool Near_l28ad84(const CVector2D& a, const CVector2D& b) {
    return Within_l28ad84(a.x, b.x) && Within_l28ad84(a.y, b.y);
}

// Whether two diagonals run between about the same points, either way round.
inline bool SameEnds_l28ad84(const UnkDiagonal_l28ad84& a, const UnkDiagonal_l28ad84& b) {
    return (Near_l28ad84(a.from.point, b.from.point) && Near_l28ad84(a.to.point, b.to.point)) ||
           (Near_l28ad84(a.from.point, b.to.point) && Near_l28ad84(a.to.point, b.from.point));
}

struct UnkDiagonalList_l28ad84 : base::UnkVtableList<UnkDiagonalNode_l28ad84> {
    // The node after the last one: a walk the original keeps.
    UnkDiagonalNode_l28ad84* End() const {
        UnkDiagonalNode_l28ad84* node = head;
        if (node) {
            do {
                node = node->next;
            } while (node);
        }
        return node;
    }

    void Add(const UnkDiagonal_l28ad84& d) {
        void* memory = allocator->Allocate(sizeof(UnkDiagonalNode_l28ad84), 8, flags);
        if (memory)
            PushBack(new (memory) UnkDiagonalNode_l28ad84(d));
    }
};

// The place in `list` of a diagonal between about the same two points, or -1.
inline s32 IndexOf_l28ad84(const UnkDiagonalList_l28ad84* list, const UnkDiagonal_l28ad84& d) {
    s32 found = -1;
    u32 index = 0;
    for (UnkDiagonalNode_l28ad84* node = list->head; node; node = node->next, ++index) {
        if (SameEnds_l28ad84(node->value, d)) {
            found = static_cast<s32>(index);
            break;
        }
    }
    return found;
}

static inline UnkManager_7100863a8c* Manager_l28ad84() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

// A 2D point as a 3D one, at depth zero.
struct UnkRaisedPoint_l28ad84 : CVector3D {
    explicit UnkRaisedPoint_l28ad84(const CVector2D& p) {
        x = p.x;
        y = p.y;
        z = 0.0f;
    }
};

// Whether a surface with normal `hit` faces a segment cast along `direction`.
static inline bool Faces_l28ad84(const CVector2D& hit, const UnkVec2Result& direction) {
    return hit.x * direction.x + hit.y * direction.y < 0.2f;
}

// The segment's direction from its end back to its start, or zero for an empty segment.
static inline CVector2D Back_l28ad84(UnkSegment2D segment) {
    CVector2D back = segment.start - segment.end;
    f32 length = Length(back);
    if (length != 0.0f)
        back = back * (1.0f / length);
    return back;
}

inline const CVector2D& XY_l28ad84(const UnkVec2Result& v) { return reinterpret_cast<const CVector2D&>(v); }
inline const CVector2D& XY_l28ad84(const CVector3D& v) { return reinterpret_cast<const CVector2D&>(v); }

struct UnkListA_l28f780;

void fn_710028ad84(UnkNavGenerator_ovb0229* self, UnkCollisionObject* entry, UnkListA_l28f780* list_) {
    auto* settings = reinterpret_cast<UnkDiagonalSettings_l28ad84*>(self);
    auto* list = reinterpret_cast<UnkDiagonalList_l28ad84*>(list_);
    CStrId name("GenerateHoleDiagonals", true);
    if (settings->radius > 0.0f) {
        UnkTracker_71008618cc* tracker = static_cast<UnkTracker_71008618cc*>(
            fn_7100d475ec(reinterpret_cast<UnkStruct_71007e44b8*>(Manager_l28ad84()), &name, 0x200));
        fn_7100d5c96c(reinterpret_cast<UnkTree_c96c*>(tracker), &static_cast<const CStrId&>(CStrId("Layer", true)), 1);
        fn_7100d59994(tracker, reinterpret_cast<base::reflection::ReflectedObject*>(entry));
        UnkOutlineShape_l28ad84* shape = reinterpret_cast<UnkOutlineCollider_l28ad84*>(entry)->shape;
        if (shape && shape->GetType() == 0x10) {
            UnkTree* tree = reinterpret_cast<UnkTree*>(tracker);
            base::global::CRntVector<UnkPolygon2D>& outlines = shape->outlines;
            for (const UnkPolygon2D& outline : outlines) {
                for (u32 i = 0; i < polygon_edges::EdgeCount(&outline); ++i) {
                    UnkSegment2D edge = polygon_edges::EdgeAt(&outline, i);
                    UnkSegment2D prev = polygon_edges::PrevEdge(&outline, i);
                    UnkRaisedPoint_l28ad84 start(edge.start);
                    list->End();
                    UnkVec2Result normal = fn_7100125e78(&edge);
                    CVector2D back = Back_l28ad84(prev);
                    bool sharp = Dot(back, XY_l28ad84(normal)) < 0.99f;
                    if (sharp) {
                        UnkSegmentHitQuery_l28ad84 query(start);
                        UnkHitSegment_l28ad84 segment(XY_l28ad84(start) + XY_l28ad84(normal),
                                                      XY_l28ad84(normal) * settings->radius * 2.0f + XY_l28ad84(start));
                        if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                            if (Faces_l28ad84(UnkFlatPoint_l28ad84(query.hit.normal), normal)) {
                                const UnkFlatPoint_l28ad84 point(query.hit.point);
                                const void* to_outline =
                                    ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(&outlines), query.hit.id);
                                const u32 to_edge = query.hit.Edge();
                                UnkDiagonal_l28ad84 diagonal = {{&outline, i, edge.start},
                                                                {to_outline, to_edge, point}};
                                if (IndexOf_l28ad84(list, diagonal) < 0)
                                    list->Add(diagonal);
                            }
                        }
                    }
                    UnkVec2Result prev_normal = fn_7100125e78(&prev);
                    if (sharp) {
                        UnkSegmentHitQuery_l28ad84 query(start);
                        UnkHitSegment_l28ad84 segment(
                            XY_l28ad84(start) + XY_l28ad84(prev_normal),
                            XY_l28ad84(prev_normal) * settings->radius * 2.0f + XY_l28ad84(start));
                        if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                            if (Faces_l28ad84(UnkFlatPoint_l28ad84(query.hit.normal), prev_normal)) {
                                const UnkFlatPoint_l28ad84 point(query.hit.point);
                                const void* to_outline =
                                    ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(&outlines), query.hit.id);
                                const u32 to_edge = query.hit.Edge();
                                UnkDiagonal_l28ad84 diagonal = {{&outline, i, edge.start},
                                                                {to_outline, to_edge, point}};
                                if (IndexOf_l28ad84(list, diagonal) < 0)
                                    list->Add(diagonal);
                            }
                        }
                    }
                }
            }
        }
    }
    fn_7100d476e4(Manager_l28ad84(), &name);
}
