// Unit 365 (navmesh::CNavMeshGenerator's neighbours): for each edge of a polyline, tests the edge
// (lengthened by 10 at both ends) against a navmesh shape, snaps each end to the end of a polygon edge it
// touches, and adds the edge to a list unless an edge with the same ends is already there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2517.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/UnkSegmentShape.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkShapeFilter_ovb0107;
struct UnkPolygon_l295550;

extern void* g_unk_7101a210f8[];

// A collision shape (0xc0 bytes) built from a segment and its destructor.
// A polyline: its points, their count and whether it closes on itself.
struct UnkNavPolyline_l29567c {
    CVector3D* points;
    u32 count;
    u8 pad_0xc[0x20];
    bool closed;  // 0x2c

    const CVector2D& Position(u32 i) const { return reinterpret_cast<const CVector2D&>(points[i]); }
    // The edge from point i to the next one (the first after the last).
    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(Position(i), count - 1 == i ? Position(0) : Position(i + 1));
    }
    // An open polyline has one edge fewer than it has points.
    u32 EdgeCount() const { return count - (!closed && count != 0 ? 1 : 0); }
};

struct UnkNavShape_l29567c {
    void** vtable;
    u8 pad_0x8[0xa0];
    u8 polygons[0x8];  // 0xa8: the polygons' pool

    s32 vf_0x18() { return reinterpret_cast<s32 (*)(UnkNavShape_l29567c*)>(vtable[0x18 / 8])(this); }
};

struct UnkNavArea_l29567c {
    u8 pad_0x0[0x158];
    UnkNavShape_l29567c* shape;  // 0x158
};

// One hit of the segment: the polygon edge (its polygon's handle, the edge's index in the low half) and
// the point.
struct UnkNavHit_l29567c {
    u32 handle;
    CVector3D point;
    u8 pad_0x10[0x20];
};

// The hits of a segment test, up to 128.
struct UnkNavHits_l29567c {
    void** vtable;
    u32 count;
    u8 storage[128 * sizeof(UnkNavHit_l29567c)];
    CVector3D origin;

    UnkNavHits_l29567c() {
        count = 0;
        vtable = g_unk_7101a210f8 + 2;
    }
    UnkNavHit_l29567c* begin() { return reinterpret_cast<UnkNavHit_l29567c*>(storage); }
    UnkNavHit_l29567c* end() { return begin() + count; }
};

// An edge of the list: each end with the polygon and the polygon edge it was snapped to.
struct UnkNavLink_l29567c {
    UnkNavPolyline_l29567c* startPolygon;
    s32 startIndex;
    CVector2D start;
    UnkNavPolyline_l29567c* endPolygon;
    s32 endIndex;
    CVector2D end;
    UnkNavLink_l29567c* next;  // 0x30
};

struct UnkNavAllocator_l29567c {
    void** vtable;
    void* vf_0x40(u64 size, u64 align, u32 arg) {
        return reinterpret_cast<void* (*)(UnkNavAllocator_l29567c*, u64, u64, u32)>(vtable[0x40 / 8])(this, size,
                                                                                                    align, arg);
    }
};

struct UnkNavLinkList_l29567c {
    u8 pad_0x0[0x8];
    u32 count;
    UnkNavLink_l29567c* head;  // 0x10
    UnkNavLink_l29567c* tail;  // 0x18
    UnkNavAllocator_l29567c* allocator;  // 0x20
    u32 allocArg;  // 0x28
};

// A segment from `start` to `end`; its cached length is not known yet.
inline void SetEnds_l29567c(UnkSegment2D* segment, const CVector2D& start, const CVector2D& end) {
    segment->start = start;
    segment->end = end;
    segment->field_0x10 = -1.0f;
}

inline UnkShapeTester_A5_b68* Tester_l29567c() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

inline bool Near_l29567c(f32 v, f32 w, f32 tolerance) {
    return v - tolerance <= w && v + tolerance >= w;
}

inline bool Near_l29567c(const CVector2D& v, const CVector2D& w, f32 tolerance) {
    return Near_l29567c(v.x, w.x, tolerance) && Near_l29567c(v.y, w.y, tolerance);
}

// Snaps `end` to an end of the edge when it is within 1 of one.
inline void Snap_l29567c(CVector2D* end, const UnkSegment2D& edge) {
    if (Near_l29567c(*end, edge.start, 1.0f))
        *end = edge.start;
    else if (Near_l29567c(*end, edge.end, 1.0f))
        *end = edge.end;
}

inline UnkNavPolyline_l29567c* Polygon_l29567c(UnkNavShape_l29567c* shape, const UnkNavHit_l29567c* hit) {
    return reinterpret_cast<UnkNavPolyline_l29567c*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(shape->polygons), hit->handle));
}

// The index of the link with these ends (either way round, within 10), or -1.
inline s32 Find_l29567c(const UnkNavLinkList_l29567c* list, const CVector2D& start, const CVector2D& end) {
    u32 index = 0;
    for (UnkNavLink_l29567c* link = list->head; link; link = link->next, index++) {
        if (Near_l29567c(link->start, start, 10.0f) && Near_l29567c(link->end, end, 10.0f))
            return index;
        if (Near_l29567c(link->start, end, 10.0f) && Near_l29567c(link->end, start, 10.0f))
            return index;
    }
    return -1;
}

inline void PushBack_l29567c(UnkNavLinkList_l29567c* list, UnkNavLink_l29567c* link) {
    if (list->count == 0) {
        list->head = link;
        list->tail = link;
    } else {
        list->tail->next = link;
        link->next = nullptr;
        list->tail = link;
    }
    list->count++;
}

// NON_MATCHING(minor): the same instructions with two callee-saved registers swapped.
void fn_710029567c(UnkNoArg, UnkCollisionObject* entry, UnkPolygon_l295550* polygon,
                   base::UnkVtableList<UnkNode30_l291390>* cuts) {
    UnkNavArea_l29567c* area = reinterpret_cast<UnkNavArea_l29567c*>(entry);
    const UnkNavPolyline_l29567c* line = reinterpret_cast<const UnkNavPolyline_l29567c*>(polygon);
    UnkNavLinkList_l29567c* links = reinterpret_cast<UnkNavLinkList_l29567c*>(cuts);
    UnkNavShape_l29567c* shape = area->shape;
    base::math::Matrix44 transform = fn_7100d36a2c(reinterpret_cast<UnkShape*>(area));
    if (!shape || shape->vf_0x18() != 0x10)
        return;

    for (u32 i = 0; i < line->EdgeCount(); ++i) {
        UnkSegment2D seg = line->Edge(i);

        // The segment lengthened by 10 at both ends; its cached length is not known yet.
        CVector2D a = seg.start;
        CVector2D b = seg.end;
        UnkSegment2D longer;
        SetEnds_l29567c(&longer, a, b);
        f32 from_x = a.x;
        f32 from_y = a.y;
        f32 to_y = b.y;
        f32 dy = to_y - from_y;
        f32 to_x = b.x;
        f32 dx = to_x - from_x;
        f32 length = sqrtf(dx * dx + dy * dy);
        if (length != 0.0f) {
            dx /= length;
            dy /= length;
        }
        f32 ox = dx * 10.0f;
        f32 oy = dy * 10.0f;
        longer.start.x = from_x - ox;
        longer.start.y = from_y - oy;
        longer.end.x = ox + to_x;
        longer.end.y = oy + to_y;
        longer.field_0x10 = -1.0f;

        UnkNavHits_l29567c hits;
        CVector2D start = seg.start;
        CVector2D end = seg.end;
        hits.origin.x = longer.start.x;
        hits.origin.y = longer.start.y;
        hits.origin.z = 0.0f;
        UnkSegmentShape segShape;
        fn_7100d693ac(&segShape, &longer);
        UnkColliderResult result =
            fn_7100d51368(Tester_l29567c(), shape, &transform, &segShape, reinterpret_cast<const base::math::Matrix44&>(segShape.data[8]),
                          reinterpret_cast<UnkShapeFilter_ovb0107*>(&hits), 0);

        UnkNavPolyline_l29567c* startPolygon = nullptr;
        UnkNavPolyline_l29567c* endPolygon = nullptr;
        s32 startIndex = -1;
        s32 endIndex = -1;
        if (result.bits & 1) {
            for (UnkNavHit_l29567c* hit = hits.begin(); hit != hits.end(); ++hit) {
                bool atStart;
                {
                    CVector2D p;
                    fn_710007b430(&p, &hit->point);
                    atStart = Near_l29567c(p, seg.start, 1.0f);
                }
                if (atStart) {
                    startPolygon = Polygon_l29567c(shape, hit);
                    startIndex = (u16)hit->handle;
                    UnkSegment2D edge = startPolygon->Edge(startIndex);
                    Snap_l29567c(&start, edge);
                    continue;
                }
                bool atEnd;
                {
                    CVector2D p;
                    fn_710007b430(&p, &hit->point);
                    atEnd = Near_l29567c(p, seg.end, 1.0f);
                }
                if (atEnd) {
                    endPolygon = Polygon_l29567c(shape, hit);
                    endIndex = (u16)hit->handle;
                    UnkSegment2D edge = endPolygon->Edge(endIndex);
                    Snap_l29567c(&end, edge);
                }
            }
        }

        if (Find_l29567c(links, start, end) < 0) {
            UnkNavLink_l29567c* link =
                static_cast<UnkNavLink_l29567c*>(links->allocator->vf_0x40(0x38, 8, links->allocArg));
            if (link) {
                link->startPolygon = startPolygon;
                link->startIndex = startIndex;
                link->start = start;
                link->endPolygon = endPolygon;
                link->endIndex = endIndex;
                link->end = end;
                link->next = nullptr;
                PushBack_l29567c(links, link);
            }
        }
        fn_7100d69400(&segShape);
    }
}
