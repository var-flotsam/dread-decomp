// game::logic::collision::CPolygonCollectionShape: sweeps a 2D shape against every edge of every polygon,
// reporting each hit to a visitor (or just flagging it when there is none).
// Names and layouts are placeholders.

#include "base/math/UnkSegment2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkTU110.h"
#include "game/UnkTU365.h"
#include "game/UnkVisitResult_b0040.h"
#include "types.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

static inline void InitSkip() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a4780), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_71726a4780)) {
            g_unk_71726a4778.value = 0;
            __cxa_guard_release(&g_unk_71726a4780);
        }
    }
}

struct UnkPolygonVertex_d65d50 {
    base::math::CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon_d65d50 {
    UnkPolygonVertex_d65d50* vertices;
    u32 count;
    u8 pad_0xc[0x2c - 0xc];
    bool closed;
    u8 pad_0x2d[0x48 - 0x2d];

    // An open polygon has one edge fewer than it has vertices.
    u32 EdgeCount() const { return count - (count != 0 && !closed); }
};
static_assert(sizeof(UnkPolygon_d65d50) == 0x48, "UnkPolygon_d65d50 layout");

struct UnkPolygonList_d65d50 {
    UnkPolygon_d65d50* data;
    u32 count;
};

struct UnkPolygonHit_d65d50 {
    const UnkPolygon_d65d50* polygon;
    u32 index;  // polygon index in the high half, edge index in the low half
    UnkContact2D contact;

    UnkPolygonHit_d65d50(const UnkPolygon_d65d50* p, u32 i, const UnkContact2D& c) : polygon(p), index(i), contact(c) {}
};
static_assert(sizeof(UnkPolygonHit_d65d50) == 0x38, "UnkPolygonHit_d65d50 layout");

struct UnkPolygonVisitor_d65d50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkVisitResult_b0040 Visit(const UnkPolygonHit_d65d50& hit);
};

UnkVisitResult_b0040 fn_7100d65d50(const UnkPolygonList_d65d50* polygons, const UnkSweep2D* sweep,
                                   UnkPolygonVisitor_d65d50* visitor) {
    InitSkip();
    UnkVisitResult_b0040 result(g_unk_71726a4778.value);
    const UnkPolygon_d65d50* end = polygons->data + polygons->count;
    u32 polygonIndex = 0;
    for (const UnkPolygon_d65d50* polygon = polygons->data; polygon != end && !(result.value & 2);
         polygon++, polygonIndex++) {
        for (u64 i = 0; !(result.value & 2) && i < polygon->EdgeCount(); i++) {
            // The last edge of a closed polygon runs back to the first vertex.
            const UnkPolygonVertex_d65d50& next =
                i == polygon->count - 1 ? polygon->vertices[0] : polygon->vertices[i + 1];
            UnkSegment2D edge(polygon->vertices[i].pos, next.pos);
            UnkContact2D contact = UnkContact2D();
            if (fn_710012bcd0(sweep, &edge, &contact)) {
                if (visitor) {
                    result.value |=
                        visitor->Visit(UnkPolygonHit_d65d50(polygon, (polygonIndex << 16) + static_cast<u32>(i), contact))
                            .value;
                } else {
                    result.value |= 3;
                }
            }
        }
    }
    return result;
}
