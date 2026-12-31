// Unit 365 (navmesh::CNavMeshGenerator): whether two outline corners may be joined by a portal: they are not
// neighbours, the line between them leaves both corners cleanly, repeats or crosses no portal of the list, and
// stays clear of the shape and of the outline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2517.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_EdgePairs.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkPolygonList_d52fcc;
struct UnkPoint2D_d52bd0;

extern char g_unk_7101a20f20[];

// Whether one of the polygons holds the point.
bool fn_71001247c8(const UnkPolygonList_d52fcc* polygons, const UnkPoint2D_d52bd0* point);

// An outline: its points, and whether the last one joins the first.
struct UnkOutline_l2a33e4 {
    CVector3D* points;
    u32 count;
    u8 pad_0xc[0x20];
    bool closed;  // 0x2c

    const CVector2D& Position(u32 i) const { return reinterpret_cast<const CVector2D&>(points[i]); }
    // The number of edges: one per point when closed, one fewer otherwise.
    u32 EdgeCount() const { return count - (!closed && count != 0 ? 1 : 0); }
    u32 Next(u32 i) const { return EdgeCount() - 1 == i ? 0 : i + 1; }
    u32 Previous(u32 i) const { return (i == 0 ? EdgeCount() : i) - 1; }
    // The edge from point i to the next one (the first after the last).
    UnkSegment2D Edge(u32 i) const { return UnkSegment2D(Position(i), count - 1 == i ? Position(0) : Position(i + 1)); }
};

// A corner of an outline: the end of the edge.
struct UnkCorner_l2a33e4 {
    CVector2D pos;
    UnkOutline_l2a33e4* outline;  // 0x8
    u32 edge;                     // 0x10
};

// A portal: the edge that ends at each corner. The free points stay zero.
struct UnkPortal_l2a33e4 {
    UnkOutline_l2a33e4* outline_a;
    u32 edge_a;
    UnkOutline_l2a33e4* outline_b;
    u32 edge_b;
    CVector2D point_a;
    CVector2D point_b;

    UnkPortal_l2a33e4(UnkOutline_l2a33e4* outline_a, u32 edge_a, UnkOutline_l2a33e4* outline_b, u32 edge_b)
        : outline_a(outline_a),
          edge_a(edge_a),
          outline_b(outline_b),
          edge_b(edge_b),
          point_a{0.0f, 0.0f},
          point_b{0.0f, 0.0f} {}
};
static_assert(sizeof(UnkPortal_l2a33e4) == 0x30, "UnkPortal_l2a33e4 layout");

struct UnkPortalNode_l2a33e4 {
    UnkPortal_l2a33e4 portal;
    UnkPortalNode_l2a33e4* next;  // 0x30
};

struct UnkPortalList_l2a33e4 {
    u8 pad_0x0[0x10];
    UnkPortalNode_l2a33e4* head;  // 0x10
};

// Whether the corner `point` may be left towards `other`, given its neighbours `previous` and `next` and how
// far the line lies along each of them.
bool fn_71002a3b0c(UnkNoArg, const CVector2D* point, const CVector2D* other, const CVector2D* previous,
                   const CVector2D* next, f32 along_previous, f32 along_next);
// Whether the portal crosses one of the list.
struct UnkEdgeCursor_b0228;
struct UnkEdgeList_2a3dbc;
bool fn_71002a3dbc(UnkNoArg, UnkEdgeCursor_b0228* edge, UnkEdgeList_2a3dbc* list);

// Whether v lies within the tolerance of target.
inline bool Within_l2a33e4(f32 v, f32 target, f32 tolerance) {
    return v - tolerance <= target && v + tolerance >= target;
}

inline bool Near_l2a33e4(const CVector2D& p, const CVector2D& q) {
    return Within_l2a33e4(p.x, q.x, 1.0f) && Within_l2a33e4(p.y, q.y, 1.0f);
}

inline const CVector2D& XY_l2a33e4(const UnkVec2Result& v) { return reinterpret_cast<const CVector2D&>(v); }

// Scales `v` to unit length, leaving a zero vector as it is.
inline void Normalize_l2a33e4(CVector2D& v) {
    f32 length = Length(v);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        v.x *= inv;
        v.y *= inv;
    }
}

// A point projected on the plane.
struct UnkFlatPoint_l2a33e4 : CVector2D {
    explicit UnkFlatPoint_l2a33e4(const CVector3D& v) { fn_710007b430(this, &v); }
};

// The unit vector from one point to the other.
inline CVector2D Direction_l2a33e4(const CVector2D& from, const CVector2D& to) {
    CVector2D v = to - from;
    Normalize_l2a33e4(v);
    return v;
}

// A contact of a collision test.
struct UnkContact_l2a33e4 {
    u32 field_0x0;
    CVector3D point;
    u8 pad_0x10[0x20];
};
static_assert(sizeof(UnkContact_l2a33e4) == 0x30, "UnkContact_l2a33e4 layout");

// The contacts a collision test reports, 128 at most.
struct UnkContacts_l2a33e4 {
    void** vtable;
    u32 count;
    u8 storage[128 * sizeof(UnkContact_l2a33e4)];  // 0xc

    UnkContacts_l2a33e4() : vtable(reinterpret_cast<void**>(g_unk_7101a20f20 + 0x10)), count(0) {}

    UnkContact_l2a33e4* begin() { return reinterpret_cast<UnkContact_l2a33e4*>(storage); }
    UnkContact_l2a33e4* end() { return begin() + count; }
    void Clear() { count = 0; }
};

// A shape's transform, then its polygons.
struct UnkShape_l2a33e4 {
    u8 pad_0x0[0x8];
    u8 transform[0xa0];  // 0x8
    u8 polygons[0x78];   // 0xa8

    const Matrix44& Transform() const { return reinterpret_cast<const Matrix44&>(transform); }
};
static_assert(sizeof(UnkShape_l2a33e4) == 0x120, "UnkShape_l2a33e4 layout");

struct UnkPolygonShape_l2a33e4 : UnkShape_l2a33e4 {
    UnkPolygonShape_l2a33e4() { fn_7100d62b04(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this)); }
    ~UnkPolygonShape_l2a33e4() { fn_7100d62bd8(this); }
    void Add(UnkOutline_l2a33e4* outline) {
        fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(this), reinterpret_cast<UnkTileOutline*>(outline));
    }
};

struct UnkLineShape_l2a33e4 {
    u8 pad_0x0[0x8];
    u8 transform[0xb8];  // 0x8

    explicit UnkLineShape_l2a33e4(const UnkSegment2D& segment) {
        fn_7100d693ac(reinterpret_cast<UnkSegmentShape*>(this), &segment);
    }
    ~UnkLineShape_l2a33e4() { fn_7100d69400(reinterpret_cast<UnkSegmentShape*>(this)); }
    const Matrix44& Transform() const { return reinterpret_cast<const Matrix44&>(transform); }
};
static_assert(sizeof(UnkLineShape_l2a33e4) == 0xc0, "UnkLineShape_l2a33e4 layout");

inline UnkShapeTester_A5_b68* Tester_l2a33e4() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return g_unk_71726a47a0;
}

// Tests the line against the shape and collects the contacts.
inline UnkColliderResult Test_l2a33e4(UnkShape_l2a33e4* shape, UnkLineShape_l2a33e4* line,
                                      UnkContacts_l2a33e4* contacts) {
    return fn_7100d51368(Tester_l2a33e4(), shape, const_cast<Matrix44*>(&shape->Transform()), line, line->Transform(),
                         reinterpret_cast<UnkShapeFilter_ovb0107*>(contacts), 0);
}

bool fn_71002a33e4(void* self, const UnkCorner_l297468* corner_a, const UnkCorner_l297468* corner_b,
                   UnkShape_l2a3088* shape_, bool inside, UnkEdgePairs_l2a3088* pairs) {
    auto* a = reinterpret_cast<const UnkCorner_l2a33e4*>(corner_a);
    auto* b = reinterpret_cast<const UnkCorner_l2a33e4*>(corner_b);
    auto* shape = reinterpret_cast<UnkShape_l2a33e4*>(shape_);
    auto* portals = reinterpret_cast<UnkPortalList_l2a33e4*>(pairs);
    UnkContacts_l2a33e4 contacts;
    if (a->outline == b->outline) {
        if (a->edge == a->outline->Next(b->edge) || a->edge == a->outline->Previous(b->edge))
            return false;
    }
    CVector2D direction = Direction_l2a33e4(a->pos, b->pos);

    UnkSegment2D edge = a->outline->Edge(a->edge);
    UnkVec2Result previous = reinterpret_cast<const UnkVec2Result&>(edge.start);
    CVector2D to_previous = XY_l2a33e4(previous) - a->pos;
    Normalize_l2a33e4(to_previous);
    UnkSegment2D next_edge = a->outline->Edge(a->outline->Next(a->edge));
    UnkVec2Result next = reinterpret_cast<const UnkVec2Result&>(next_edge.end);
    CVector2D to_next = XY_l2a33e4(next) - a->pos;
    Normalize_l2a33e4(to_next);

    f32 along_next = Dot(direction, to_next);
    if (Within_l2a33e4(along_next, 1.0f, 1e-5f))
        return false;
    f32 along_previous = Dot(direction, to_previous);
    if (Within_l2a33e4(along_previous, 1.0f, 1e-5f))
        return false;
    if (!fn_71002a3b0c(UnkNoArg(), &a->pos, &b->pos, &XY_l2a33e4(previous), &XY_l2a33e4(next), along_previous,
                       along_next))
        return false;

    {
        UnkPortal_l2a33e4 portal(a->outline, a->edge, b->outline, b->edge);
        for (UnkPortalNode_l2a33e4* node = portals->head; node; node = node->next) {
            if (fn_71002a554c(reinterpret_cast<const UnkEdgePair_l2a554c*>(&node->portal),
                              reinterpret_cast<const UnkEdgePair_l2a554c*>(&portal)))
                return false;
        }
        if (fn_71002a3dbc(UnkNoArg(), reinterpret_cast<UnkEdgeCursor_b0228*>(&portal),
                          reinterpret_cast<UnkEdgeList_2a3dbc*>(portals)))
            return false;

        CVector2D middle = b->pos + (a->pos - b->pos) * 0.5f;
        bool blocked = false;
        {
            UnkLineShape_l2a33e4 line(UnkSegment2D(a->pos, b->pos));
            contacts.Clear();
            if (shape) {
                blocked = !fn_71001247c8(reinterpret_cast<const UnkPolygonList_d52fcc*>(shape->polygons),
                                         reinterpret_cast<const UnkPoint2D_d52bd0*>(&middle));
                if (!blocked) {
                    UnkColliderResult result = Test_l2a33e4(shape, &line, &contacts);
                    if (result.bits & 1) {
                        bool hits = contacts.count == 0;
                        if (!hits) {
                            for (UnkContact_l2a33e4* contact = contacts.begin(); contact != contacts.end(); ++contact) {
                                if (!Near_l2a33e4(UnkFlatPoint_l2a33e4(contact->point), a->pos) &&
                                    !Near_l2a33e4(UnkFlatPoint_l2a33e4(contact->point), b->pos)) {
                                    hits = true;
                                    break;
                                }
                            }
                        }
                        blocked = hits;
                    }
                }
            }
            if (!blocked && inside) {
                blocked = !fn_7100116de0(reinterpret_cast<UnkEntry*>(a->outline), &middle, false, true, 1.0f);
                if (!blocked) {
                    UnkPolygonShape_l2a33e4 outline;
                    outline.Add(a->outline);
                    UnkColliderResult result = Test_l2a33e4(&outline, &line, &contacts);
                    if (result.bits & 1) {
                        bool hits = contacts.count == 0;
                        if (!hits) {
                            for (UnkContact_l2a33e4* contact = contacts.begin(); contact != contacts.end(); ++contact) {
                                if (!Near_l2a33e4(UnkFlatPoint_l2a33e4(contact->point), a->pos) &&
                                    !Near_l2a33e4(UnkFlatPoint_l2a33e4(contact->point), b->pos)) {
                                    hits = true;
                                    break;
                                }
                            }
                        }
                        blocked = hits;
                    }
                }
            }
        }
        if (blocked)
            return false;
    }
    return true;
}
