// UnkTU365 (navmesh::CNavMeshGenerator): the "GenerateVerticalAndHorizontalDiagonals" pass: from each vertex of
// the object's polygons casts a ray along every axis direction that lies inside the polygon there, and adds a cut
// from the vertex to where the ray ends to `list`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/RefCounted.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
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

struct UnkCollisionObject;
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

// A 0x48-byte polygon of unit 108: its vertices, then a cached length, flags, bounds and winding state.
struct UnkPolygon_l28b724 {
    CRntVector<CVector3D> vertices;
    f32 field_0x28;
    bool closed;  // 0x2c
    u8 pad_0x2d[0x1b];

    // An open polygon has one segment fewer than it has vertices.
    u32 SegmentCount() const { return vertices.count - (!closed && vertices.count != 0); }
    u32 Next(u32 i) const { return i == SegmentCount() - 1 ? 0 : i + 1; }
    u32 Previous(u32 i) const { return i == 0 ? SegmentCount() - 1 : i - 1; }

    // The segment from vertex i to the next one, the last wrapping round to the first.
    UnkSegment2D Segment(u32 i) const {
        const CVector3D* from = &vertices.data[i];
        const CVector3D* to = i == vertices.count - 1 ? &vertices.data[0] : &vertices.data[i + 1];
        return UnkSegment2D(reinterpret_cast<const CVector2D&>(*from), reinterpret_cast<const CVector2D&>(*to));
    }

    // The segment that ends where segment i starts: an open polygon has none before its first, so a point.
    UnkSegment2D SegmentBefore(u32 i) const {
        if (!closed && i == 0) {
            UnkSegment2D first = Segment(0);
            return UnkSegment2D(first.start, first.start);
        }
        return Segment(Previous(i));
    }
};
static_assert(sizeof(UnkPolygon_l28b724) == 0x48, "UnkPolygon_l28b724 layout");

struct UnkPolygons_l28b724 {
    UnkPolygon_l28b724* data;
    u32 count;

    const UnkPolygon_l28b724* begin() const { return data; }
    const UnkPolygon_l28b724* end() const { return data + count; }

    // The polygon a hit's id names.
    const UnkPolygon_l28b724* OfHit(u32 id) {
        return reinterpret_cast<const UnkPolygon_l28b724*>(
            ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(this), id));
    }
};

// A collision shape: kind 16 holds polygons.
struct UnkShape_l28b724 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();
    u8 pad_0x8[0xa0];
    UnkPolygons_l28b724 polygons;  // 0xa8
};
static_assert(__builtin_offsetof(UnkShape_l28b724, polygons) == 0xa8, "UnkShape_l28b724 layout");

struct UnkObject_l28b724 {
    u8 pad_0x0[0x158];
    UnkShape_l28b724* shape;  // 0x158
};

// A hit object, released through its vtable when its count drops to zero.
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

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two vectors and flags.
struct UnkHit_l28b724 {
    UnkHitRef_l28b724 object;
    UnkHitRef_l28b724 field_0x8;
    s32 id;  // 0x10, the segment in the low half
    CVector3D point;
    CVector3D field_0x20;
    CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l28b724()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l28b724) == 0x48, "UnkHit_l28b724 layout");

// The segment query's callback object: the closest hit so far and the ray's origin.
struct UnkRayQuery_l28b724 {
    void** vtable;
    UnkHit_l28b724 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkRayQuery_l28b724(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkRayQuery_l28b724() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkRay_l28b724 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkRay_l28b724(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// An end of a cut: a point on a polygon's segment.
struct UnkCutEnd_l28b724 {
    const UnkPolygon_l28b724* polygon;
    u32 segment;
    CVector2D point;

    UnkCutEnd_l28b724(const UnkPolygon_l28b724* polygon_, u32 segment_, const CVector2D& at)
        : polygon(polygon_), segment(segment_) {
        point.x = at.x;
        point.y = at.y;
    }
};

struct UnkCut_l28b724 {
    UnkCutEnd_l28b724 from;
    UnkCutEnd_l28b724 to;  // 0x18
};
static_assert(sizeof(UnkCut_l28b724) == 0x30, "UnkCut_l28b724 layout");

void fn_710028ce1c(UnkNoArg, const UnkCut_l28b724* cut, UnkListA_l291390* list);

static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

static inline bool Near(f32 a, f32 b, f32 tolerance) { return a - tolerance <= b && a + tolerance >= b; }

static inline bool PointsNear(const CVector2D& a, const CVector2D& b, f32 tolerance) {
    return Near(a.x, b.x, tolerance) && Near(a.y, b.y, tolerance);
}

// The 2D points' compare, within the common tolerance.
static inline bool PointsEqual(const CVector2D& a, const CVector2D& b) {
    return a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x && a.y - g_unk_7101647774 <= b.y &&
           a.y + g_unk_7101647774 >= b.y;
}

static inline const CVector2D* FindPoint(const CRntVector<CVector2D>& points, const CVector2D& point) {
    for (u32 i = 0; i < points.count; ++i) {
        if (PointsEqual(points.data[i], point))
            return &points.data[i];
    }
    return &points.data[points.count];
}

// The point `length` along `dir` from `from`.
static inline CVector2D Toward(const CVector2D& from, const CVector2D& dir, f32 length) {
    return CVector2D{from.x + length * dir.x, from.y + length * dir.y};
}

void fn_710028b724(UnkNavGenerator_ovb0229* self, UnkCollisionObject* entry, UnkListA_l291390* list, void* extra,
                   f32 value) {
    // With `extra`, only the vertices it lists.
    auto* only = static_cast<const CRntVector<CVector2D>*>(extra);
    CStrId name("GenerateVerticalAndHorizontalDiagonals", true);
    UnkTracker_71008618cc* tracker = static_cast<UnkTracker_71008618cc*>(
        fn_7100d475ec(reinterpret_cast<UnkStruct_71007e44b8*>(Manager()), &name, 0x200));
    fn_7100d5c96c(reinterpret_cast<UnkTree_c96c*>(tracker), &static_cast<const CStrId&>(CStrId("Layer", true)), 1);
    fn_7100d59994(tracker, reinterpret_cast<base::reflection::ReflectedObject*>(entry));

    UnkShape_l28b724* shape = reinterpret_cast<UnkObject_l28b724*>(entry)->shape;
    if (shape && shape->GetKind() == 16) {
        UnkTree* tree = reinterpret_cast<UnkTree*>(tracker);
        UnkPolygons_l28b724* polygons = &shape->polygons;
        for (const UnkPolygon_l28b724& polygon : *polygons) {
            for (u32 i = 0; i < polygon.SegmentCount(); ++i) {
                UnkSegment2D segment = polygon.Segment(i);
                UnkSegment2D before = polygon.SegmentBefore(i);
                CVector2D point = segment.start;
                if (only && only->count != 0 && FindPoint(*only, point) == &only->data[only->count])
                    continue;
                bool right = fn_71001269ac(&before, &segment, &g_unk_7101648cbc);
                bool left = fn_71001269ac(&before, &segment, &g_unk_7101648cc4);
                bool up = fn_71001269ac(&before, &segment, &g_unk_7101648ccc);
                bool down = fn_71001269ac(&before, &segment, &g_unk_7101648cd4);
                if (right) {
                    const CVector2D direction = {1.0f, 0.0f};
                    UnkRayQuery_l28b724 query(CVector3D{point.x, point.y, 0.0f});
                    UnkRay_l28b724 ray(Toward(point, direction, 1.0f), Toward(point, direction, value + 5.0f));
                    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&ray), &query, 2)) {
                        CVector2D end;
                        fn_710007b430(&end, &query.hit.point);
                        const UnkPolygon_l28b724* other = polygons->OfHit(query.hit.id);
                        u32 index = static_cast<u16>(query.hit.id);
                        UnkSegment2D side = other->Segment(index);
                        // At a corner, slide back along the sides that lie on the ray towards the vertex.
                        if (PointsNear(side.start, end, 0.1f)) {
                            u32 next = other->Previous(index);
                            UnkSegment2D along = other->Segment(next);
                            while (Near(along.start.y, along.end.y, 1.0f) && Near(along.start.y, end.y, 1.0f) &&
                                   along.start.x < end.x) {
                                end.x = along.start.x;
                                end.y = along.start.y;
                                index = next;
                                next = other->Previous(index);
                                UnkSegment2D step = other->Segment(next);
                                fn_7100125b44(&along, &step);
                            }
                        } else if (PointsNear(side.end, end, 0.1f)) {
                            u32 next = other->Next(index);
                            UnkSegment2D along = other->Segment(next);
                            while (Near(along.start.y, along.end.y, 1.0f) && Near(along.end.y, end.y, 1.0f) &&
                                   along.end.x < end.x) {
                                end.x = along.end.x;
                                end.y = along.end.y;
                                index = next;
                                next = other->Next(index);
                                UnkSegment2D step = other->Segment(next);
                                fn_7100125b44(&along, &step);
                            }
                        }
                        UnkCut_l28b724 cut = {UnkCutEnd_l28b724(&polygon, i, segment.start), UnkCutEnd_l28b724(other, index, end)};
                        fn_710028ce1c(UnkNoArg(), &cut, list);
                    }
                }
                if (left) {
                    const CVector2D direction = {-1.0f, 0.0f};
                    UnkRayQuery_l28b724 query(CVector3D{point.x, point.y, 0.0f});
                    UnkRay_l28b724 ray(Toward(point, direction, 1.0f), Toward(point, direction, value + 5.0f));
                    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&ray), &query, 2)) {
                        CVector2D end;
                        fn_710007b430(&end, &query.hit.point);
                        const UnkPolygon_l28b724* other = polygons->OfHit(query.hit.id);
                        u32 index = static_cast<u16>(query.hit.id);
                        UnkSegment2D side = other->Segment(index);
                        // At a corner, slide back along the sides that lie on the ray towards the vertex.
                        if (PointsNear(side.start, end, 0.1f)) {
                            u32 next = other->Previous(index);
                            UnkSegment2D along = other->Segment(next);
                            while (Near(along.start.y, along.end.y, 1.0f) && Near(along.start.y, end.y, 1.0f) &&
                                   along.start.x > end.x) {
                                end.x = along.start.x;
                                end.y = along.start.y;
                                index = next;
                                next = other->Previous(index);
                                UnkSegment2D step = other->Segment(next);
                                fn_7100125b44(&along, &step);
                            }
                        } else if (PointsNear(side.end, end, 0.1f)) {
                            u32 next = other->Next(index);
                            UnkSegment2D along = other->Segment(next);
                            while (Near(along.start.y, along.end.y, 1.0f) && Near(along.end.y, end.y, 1.0f) &&
                                   along.end.x > end.x) {
                                end.x = along.end.x;
                                end.y = along.end.y;
                                index = next;
                                next = other->Next(index);
                                UnkSegment2D step = other->Segment(next);
                                fn_7100125b44(&along, &step);
                            }
                        }
                        UnkCut_l28b724 cut = {UnkCutEnd_l28b724(&polygon, i, segment.start), UnkCutEnd_l28b724(other, index, end)};
                        fn_710028ce1c(UnkNoArg(), &cut, list);
                    }
                }
                if (up) {
                    const CVector2D direction = {0.0f, 1.0f};
                    UnkRayQuery_l28b724 query(CVector3D{point.x, point.y, 0.0f});
                    UnkRay_l28b724 ray(Toward(point, direction, 1.0f), Toward(point, direction, value + 5.0f));
                    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&ray), &query, 2)) {
                        CVector2D end;
                        fn_710007b430(&end, &query.hit.point);
                        const UnkPolygon_l28b724* other = polygons->OfHit(query.hit.id);
                        u32 index = static_cast<u16>(query.hit.id);
                        UnkSegment2D side = other->Segment(index);
                        // At a corner, slide back along the sides that lie on the ray towards the vertex.
                        if (PointsNear(side.start, end, 0.1f)) {
                            u32 next = other->Previous(index);
                            UnkSegment2D along = other->Segment(next);
                            while (Near(along.start.x, along.end.x, 1.0f) && Near(along.start.x, end.x, 1.0f) &&
                                   along.start.y < end.y) {
                                end.x = along.start.x;
                                end.y = along.start.y;
                                index = next;
                                next = other->Previous(index);
                                UnkSegment2D step = other->Segment(next);
                                fn_7100125b44(&along, &step);
                            }
                        } else if (PointsNear(side.end, end, 0.1f)) {
                            u32 next = other->Next(index);
                            UnkSegment2D along = other->Segment(next);
                            while (Near(along.start.x, along.end.x, 1.0f) && Near(along.end.x, end.x, 1.0f) &&
                                   along.end.y < end.y) {
                                end.x = along.end.x;
                                end.y = along.end.y;
                                index = next;
                                next = other->Next(index);
                                UnkSegment2D step = other->Segment(next);
                                fn_7100125b44(&along, &step);
                            }
                        }
                        UnkCut_l28b724 cut = {UnkCutEnd_l28b724(&polygon, i, segment.start), UnkCutEnd_l28b724(other, index, end)};
                        fn_710028ce1c(UnkNoArg(), &cut, list);
                    }
                }
                if (down) {
                    const CVector2D direction = {0.0f, -1.0f};
                    UnkRayQuery_l28b724 query(CVector3D{point.x, point.y, 0.0f});
                    UnkRay_l28b724 ray(Toward(point, direction, 1.0f), Toward(point, direction, value + 5.0f));
                    if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&ray), &query, 2)) {
                        CVector2D end;
                        fn_710007b430(&end, &query.hit.point);
                        const UnkPolygon_l28b724* other = polygons->OfHit(query.hit.id);
                        u32 index = static_cast<u16>(query.hit.id);
                        UnkSegment2D side = other->Segment(index);
                        // At a corner, slide back along the sides that lie on the ray towards the vertex.
                        if (PointsNear(side.start, end, 0.1f)) {
                            u32 next = other->Previous(index);
                            UnkSegment2D along = other->Segment(next);
                            while (Near(along.start.x, along.end.x, 1.0f) && Near(along.start.x, end.x, 1.0f) &&
                                   along.start.y > end.y) {
                                end.x = along.start.x;
                                end.y = along.start.y;
                                index = next;
                                next = other->Previous(index);
                                UnkSegment2D step = other->Segment(next);
                                fn_7100125b44(&along, &step);
                            }
                        } else if (PointsNear(side.end, end, 0.1f)) {
                            u32 next = other->Next(index);
                            UnkSegment2D along = other->Segment(next);
                            while (Near(along.start.x, along.end.x, 1.0f) && Near(along.end.x, end.x, 1.0f) &&
                                   along.end.y > end.y) {
                                end.x = along.end.x;
                                end.y = along.end.y;
                                index = next;
                                next = other->Next(index);
                                UnkSegment2D step = other->Segment(next);
                                fn_7100125b44(&along, &step);
                            }
                        }
                        UnkCut_l28b724 cut = {UnkCutEnd_l28b724(&polygon, i, segment.start), UnkCutEnd_l28b724(other, index, end)};
                        fn_710028ce1c(UnkNoArg(), &cut, list);
                    }
                }
            }
        }
    }
    fn_7100d476e4(Manager(), &name);
}
