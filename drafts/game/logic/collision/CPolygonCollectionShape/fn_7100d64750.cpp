// game::logic::collision::CPolygonCollectionShape's unit: one polygon collection against another placed at
// an offset. Every pair of polygons whose bounds meet is tested edge against edge; with the flag set and no
// edge contact, a polygon holding the other's first vertex is reported too. Hits go to the query's sink
// until it asks to stop (bit 1). Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkLocalQuery.h"
#include "game/UnkTU108.h"
#include "game/UnkTU365.h"
#include "game/UnkVisitResult_b0040.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The empty result, built once.
static inline UnkColliderResult NoContact() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a4780), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_71726a4780)) {
            g_unk_71726a4778.value = 0;
            __cxa_guard_release(&g_unk_71726a4780);
        }
    }
    return UnkColliderResult(g_unk_71726a4778.value);
}

struct UnkContactPoint {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    u32 field_0x24;
    u32 flags;
};
static_assert(sizeof(UnkContactPoint) == 0x2c, "UnkContactPoint layout");

struct UnkContact_710012be70 : UnkContactPoint {};

bool fn_710012be70(const UnkSegment2D* a, const UnkSegment2D* b, UnkContact_710012be70* out, bool collinear,
                   f32 tolerance);

template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPoint points[N];
};

struct UnkPolygonVertex {
    CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon2D_710012be70 {
    UnkPolygonVertex* vertices;
    u32 count;
    u8 unk_0xc[0x1c];
    f32 field_0x28;
    u8 closed;
    u8 stale;
    u8 pad_0x2e[2];
    UnkBox2D bounds;
    u8 unk_0x40[8];
};
static_assert(sizeof(UnkPolygon2D_710012be70) == 0x48, "UnkPolygon2D_710012be70 layout");

static inline u32 EdgeCount(const UnkPolygon2D_710012be70& p) {
    return p.count - (!p.closed & (p.count != 0));
}

struct UnkPolygonCollection2D {
    UnkPolygon2D_710012be70* polygons;
    u32 count;
};

struct UnkPolygonHit {
    const UnkPolygon2D_710012be70* polygon;
    u32 handle;
    UnkContactPoint point;
};
static_assert(sizeof(UnkPolygonHit) == 0x38, "UnkPolygonHit layout");

// Whether the point lies inside the polygon.
static inline bool Contains(UnkPolygon2D_710012be70* poly, CVector2D* p) {
    return fn_7100116de0(reinterpret_cast<UnkEntry*>(poly), p, 1, 1, 1.0f);
}

// Reports the polygon `inside` holding the point `pos` (a vertex of the other) to the query.
static inline UnkColliderResult ReportInside(UnkPolygon2D_710012be70* inside, u32 handle, const CVector2D& pos,
                                             f32 z, UnkLocalQuery* query) {
    if (!query)
        return UnkColliderResult(3);
    return query->vf_0x10(UnkPolygonHit{inside, handle,
                                        UnkContactPoint{CVector3D{pos.x, pos.y, z}, CVector3D{0.0f, 0.0f, 0.0f},
                                                        CVector3D{0.0f, 0.0f, 0.0f}, 0, 8}});
}

UnkColliderResult fn_7100d64750(UnkPolygonCollection2D* self, UnkPolygonCollection2D* other, const CVector2D* offset,
                                bool test_inside, UnkLocalQuery* query) {
    UnkColliderResult result = NoContact();
    UnkPolygon2D_710012be70* a_end = self->polygons + self->count;
    for (UnkPolygon2D_710012be70* a = self->polygons; self->count && a != a_end && !(result.bits & 2); ++a) {
        UnkPolygon2D_710012be70* b = other->polygons;
        UnkPolygon2D_710012be70* b_end = b + other->count;
        if (a->stale)
            fn_7100119b88(reinterpret_cast<UnkPolygon2D*>(a));
        UnkBox2D a_box = {offset->x + a->bounds.x0, offset->y + a->bounds.y0, offset->x + a->bounds.x1,
                          offset->y + a->bounds.y1};
        u32 b_index = 0;
        for (; b != b_end && !(result.bits & 2); ++b, ++b_index) {
            if (b->stale)
                fn_7100119b88(reinterpret_cast<UnkPolygon2D*>(b));
            UnkBox2D b_box = b->bounds;
            UnkContactBuffer<4> boxes;
            boxes.count = 0;
            if (!fn_710012b330(&a_box, &b_box, &boxes, true))
                continue;
            bool found = false;
            for (u64 i = 0; !(result.bits & 2) && i < EdgeCount(*a); ++i) {
                const UnkPolygonVertex* av = &a->vertices[i];
                UnkSegment2D a_edge(av->pos, (i == a->count - 1 ? a->vertices : av + 1)->pos);
                a_edge.start.x = offset->x + a_edge.start.x;
                a_edge.end.x = offset->x + a_edge.end.x;
                a_edge.start.y = offset->y + a_edge.start.y;
                a_edge.end.y = offset->y + a_edge.end.y;
                UnkBox2D a_edge_box;
                a_edge_box.x0 = a_edge.end.x > a_edge.start.x ? a_edge.start.x : a_edge.end.x;
                a_edge_box.x1 = a_edge.end.x < a_edge.start.x ? a_edge.start.x : a_edge.end.x;
                a_edge_box.y0 = a_edge.end.y > a_edge.start.y ? a_edge.start.y : a_edge.end.y;
                a_edge_box.y1 = a_edge.end.y < a_edge.start.y ? a_edge.start.y : a_edge.end.y;
                for (u64 j = 0; !(result.bits & 2) && j < EdgeCount(*b); ++j) {
                    const UnkPolygonVertex* bv = &b->vertices[j];
                    UnkSegment2D b_edge(bv->pos, (j == b->count - 1 ? b->vertices : bv + 1)->pos);
                    UnkBox2D b_edge_box;
                    b_edge_box.x0 = b_edge.end.x > b_edge.start.x ? b_edge.start.x : b_edge.end.x;
                    b_edge_box.x1 = b_edge.end.x < b_edge.start.x ? b_edge.start.x : b_edge.end.x;
                    b_edge_box.y0 = b_edge.end.y > b_edge.start.y ? b_edge.start.y : b_edge.end.y;
                    b_edge_box.y1 = b_edge.end.y < b_edge.start.y ? b_edge.start.y : b_edge.end.y;
                    UnkContactBuffer<4> edge_boxes;
                    edge_boxes.count = 0;
                    if (!fn_710012b330(&a_edge_box, &b_edge_box, &edge_boxes, true))
                        continue;
                    UnkContact_710012be70 contact = {};
                    if (!fn_710012be70(&a_edge, &b_edge, &contact, false, 0.0f))
                        continue;
                    contact.point.x -= offset->x;
                    contact.point.y -= offset->y;
                    contact.flags |= 8;
                    if (query)
                        result.bits |= query->vf_0x10(UnkPolygonHit{b, (b_index << 16) + (u32)j,
                                                         UnkContactPoint{contact.point, contact.normal_a, contact.normal_b, contact.field_0x24, contact.flags}}).bits;
                    else
                        result.bits |= 3;
                    found = true;
                }
            }
            if (found || !test_inside)
                continue;
            if (a->closed && a->count >= 3 && b->count) {
                CVector2D p = {b->vertices[0].pos.x - offset->x, b->vertices[0].pos.y - offset->y};
                if (Contains(a, &p))
                    result.bits |= ReportInside(b, b_index << 16, p, b->field_0x28, query).bits;
            }
            if (b->closed && b->count >= 3 && a->count) {
                CVector2D p = {a->vertices[0].pos.x + offset->x, a->vertices[0].pos.y + offset->y};
                if (Contains(b, &p))
                    result.bits |= ReportInside(b, b_index << 16, p, a->field_0x28, query).bits;
            }
        }
    }
    return result;
}
