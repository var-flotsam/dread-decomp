// CSamusMagnetGloveMovementState::CParams's unit (unit 1466): takes the polygon edge next to the current one
// along a direction, picks the action for moving onto it (a wall, or a ceiling facing down) and gives the
// edge's handle. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTrackOwner_ovb0082.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "game/malloc.h"
#include "types.h"

// As its definition (src/game/UnkTU108/fn_71001186d8.cpp) has it.
struct UnkPolygon108;
// As its definition (src/game/UnkTU108/UnkTU108_Polygon_ovb0178.cpp) has it.
struct UnkPolygon2D;
u32 fn_710011884c(UnkPolygon2D* polygon, u32 vertex, const UnkVec2Result* dir);

namespace {

struct UnkMagnetPolygon_l9ae110 {
    base::math::CVector3D* vertices;
    u32 count;
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    u32 EdgeCount() const { return count - (!closed & (count != 0)); }

    UnkSegment2D Edge(u32 i) const {
        const base::math::CVector3D* cur = &vertices[i];
        const base::math::CVector3D* next = count - 1 == i ? vertices : &vertices[i + 1];
        return UnkSegment2D(*reinterpret_cast<const base::math::CVector2D*>(cur),
                            *reinterpret_cast<const base::math::CVector2D*>(next));
    }

    // The edges next to edge i, wrapping round.
    UnkSegment2D EdgeAfter(u32 i) const { return Edge(EdgeCount() - 1 == i ? 0 : i + 1); }
    UnkSegment2D EdgeBefore(u32 i) const { return Edge((i != 0 ? i : EdgeCount()) - 1); }
};

}  // namespace

// A zero-length edge at a point.
static inline UnkSegment2D PointEdge(const base::math::CVector2D& point) {
    return UnkSegment2D(point, point);
}

static inline void Assign(UnkSegment2D* seg, const UnkSegment2D& other) {
    fn_7100125b44(seg, &other);
}

static inline f32 Dot(const UnkVec2Result& v, f32 x, f32 y) {
    return v.x * x + v.y * y;
}

struct UnkMagnetCollection_l9ae110 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetType();
    u8 pad_0x8[0xa0];
    u8 polygons[1];  // 0xa8
};

struct UnkMagnetShape_l9ae110 {
    u8 pad_0x0[0x158];
    UnkMagnetCollection_l9ae110* collection;
};

struct UnkMagnetFloor_l9ae110 {
    u8 pad_0x0[0x10];
    UnkMagnetShape_l9ae110* shape;
};

struct UnkMagnetState_l9ae110 {
    u8 pad_0x0[0x30];
    UnkTrackOwner_ovb0082* owner;  // 0x30
    u8 pad_0x38[0x1d0 - 0x38];
    base::math::CVector2D start;  // 0x1d0
    base::math::CVector2D end;    // 0x1d8
    u8 pad_0x1e0[4];
    u32 handle;  // 0x1e4: polygon index in the high half, edge index in the low one
    u8 pad_0x1e8[8];
    UnkMagnetFloor_l9ae110* floor;  // 0x1f0
};

// Picks the action for moving from edge `index` onto the one beside it, and gives that edge's handle.
static inline bool MoveToNeighbour(UnkMagnetState_l9ae110* self, UnkMagnetPolygon_l9ae110* polygon, u32 index,
                                   const base::math::CVector2D* dir, ActionInsertRequest* request, u32* outHandle) {
    UnkSegment2D seg;
    seg.start.x = 0.0f;
    seg.start.y = 0.0f;
    seg.end.x = 0.0f;
    seg.end.y = 0.0f;
    seg.field_0x10 = -1.0f;

    u32 side = fn_71001186d8(reinterpret_cast<const UnkPolygon108*>(polygon), index, dir);
    if (side == 0 || side == 2) {
        // The edge after this one; past the end of an open polygon, its end point.
        Assign(&seg, !polygon->closed && polygon->EdgeCount() - 1 <= index ? PointEdge(polygon->Edge(index).end)
                                                                           : polygon->EdgeAfter(index));
    } else {
        // The edge before this one; before the start of an open polygon, its start point.
        Assign(&seg,
               (index == 0) & !polygon->closed ? PointEdge(polygon->Edge(0).start) : polygon->EdgeBefore(index));
    }

    if (fn_7100125fbc(&seg) == 0.0f)
        return false;

    f32 horizontal = Dot(fn_7100125e78(&seg), 1.0f, 0.0f);
    f32 vertical = Dot(fn_7100125e78(&seg), 0.0f, 1.0f);
    f32 selfMid = (self->start.y + self->end.y) * 0.5f;
    f32 segMid = (seg.start.y + seg.end.y) * 0.5f;

    if (!(fabsf(horizontal) >= 0.98f)) {
        if (!(vertical < 0.0f))
            return false;
        request->action = selfMid < segMid ? (s64)0xbfc51510f201d16eULL : (s64)0x14c47975425f196fULL;
    } else if (selfMid < segMid) {
        request->action = (s64)0x107f418f9625fc60ULL;
        UnkTrackQuery query = {fn_7100c5d5cc(), nullptr, -1.0f};
        fn_710117b08c(self->owner->animation, &query);
        if (query.result)
            reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(request);
    } else {
        request->action = (s64)0x01de35e12d5a4fd8ULL;
    }
    request->insertFlags.bits |= 1;
    *outHandle = (self->handle >> 16) << 16 |
                 (u16)fn_710011884c(reinterpret_cast<UnkPolygon2D*>(polygon), index,
                                    reinterpret_cast<const UnkVec2Result*>(dir));
    return true;
}

bool fn_71009ae110(UnkMagnetState_l9ae110* self, const base::math::CVector2D* dir, ActionInsertRequest* request,
                   u32* outHandle) {
    UnkMagnetCollection_l9ae110* collection = self->floor->shape->collection;
    UnkMagnetCollection_l9ae110* polygons = collection && collection->GetType() == 16 ? collection : nullptr;
    UnkMagnetPolygon_l9ae110* polygon = reinterpret_cast<UnkMagnetPolygon_l9ae110*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons->polygons), self->handle));
    return MoveToNeighbour(self, polygon, (u16)self->handle, dir, request, outHandle);
}
