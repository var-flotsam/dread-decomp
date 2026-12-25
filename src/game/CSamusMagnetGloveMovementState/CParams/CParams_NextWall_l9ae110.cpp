// CSamusMagnetGloveMovementState::CParams's unit (unit 1466): takes the polygon edge next to the current one
// along a direction, picks the action for moving onto it (a wall, or a surface facing down) and gives the
// edge's handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

using base::math::CVector2D;
using base::math::CVector3D;

// As its definition (src/game/UnkTU108/fn_71001186d8.cpp) has it.
struct UnkPolygon108;
// As its definition (src/game/UnkTU108/UnkTU108_Polygon_ovb0178.cpp) has it.
struct UnkPolygon2D;
u32 fn_710011884c(UnkPolygon2D* polygon, u32 vertex, const UnkVec2Result* dir);

static inline void Assign(UnkSegment2D* self, const UnkSegment2D& other) {
    fn_7100125b44(self, &other);
}

namespace {

struct UnkMagnetPolygon_l9ae110 {
    CVector3D* vertices;
    u32 count;
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    u32 EdgeCount() const { return count - (!closed & (count != 0)); }

    UnkSegment2D Edge(u32 i) const {
        const CVector3D* cur = &vertices[i];
        const CVector3D* next = count - 1 == i ? vertices : &vertices[i + 1];
        return UnkSegment2D(*reinterpret_cast<const CVector2D*>(cur),
                                     *reinterpret_cast<const CVector2D*>(next));
    }

    // The edge after edge i; past the end of an open polygon, its end point.
    UnkSegment2D NextEdge(u32 i) const {
        if (!closed && EdgeCount() - 1 <= i) {
            UnkSegment2D last = Edge(i);
            return UnkSegment2D(last.end, last.end);
        }
        return Edge(EdgeCount() - 1 == i ? 0 : i + 1);
    }

    // The edge before edge i; before the start of an open polygon, its start point.
    UnkSegment2D PrevEdge(u32 i) const {
        if ((i != 0) | (closed != 0))
            return Edge((i != 0 ? i : EdgeCount()) - 1);
        UnkSegment2D first = Edge(0);
        return UnkSegment2D(first.start, first.start);
    }
};

}  // namespace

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
    CVector2D start;  // 0x1d0
    CVector2D end;    // 0x1d8
    u8 pad_0x1e0[4];
    u32 handle;  // 0x1e4: polygon index in the high half, edge index in the low one
    u8 pad_0x1e8[8];
    UnkMagnetFloor_l9ae110* floor;  // 0x1f0
};

static inline f32 Dot(const UnkVec2Result& v, f32 x, f32 y) {
    return v.x * x + v.y * y;
}

bool fn_71009ae110(UnkMagnetState_l9ae110* self, const CVector2D* dir, ActionInsertRequest* request, u32* outHandle) {
    UnkMagnetCollection_l9ae110* collection = self->floor->shape->collection;
    UnkMagnetCollection_l9ae110* polygons = collection && collection->GetType() == 16 ? collection : nullptr;
    UnkMagnetPolygon_l9ae110* polygon = reinterpret_cast<UnkMagnetPolygon_l9ae110*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons->polygons), self->handle));
    u32 index = (u16)self->handle;

    UnkSegment2D edge;
    edge.start.x = 0.0f;
    edge.start.y = 0.0f;
    edge.end.x = 0.0f;
    edge.end.y = 0.0f;
    edge.field_0x10 = -1.0f;

    u32 side = fn_71001186d8(reinterpret_cast<const UnkPolygon108*>(polygon), index, dir);
    if (side == 0 || side == 2)
        Assign(&edge, polygon->NextEdge(index));
    else
        Assign(&edge, polygon->PrevEdge(index));

    if (fn_7100125fbc(&edge) == 0.0f)
        return false;

    f32 horizontal = Dot(fn_7100125e78(&edge), 1.0f, 0.0f);
    f32 vertical = Dot(fn_7100125e78(&edge), 0.0f, 1.0f);
    f32 selfMid = (self->start.y + self->end.y) * 0.5f;
    f32 edgeMid = (edge.start.y + edge.end.y) * 0.5f;

    if (fabsf(horizontal) >= 0.98f) {
        if (selfMid < edgeMid) {
            request->action = (s64)0x107f418f9625fc60ULL;
            UnkTrackQuery query = {fn_7100c5d5cc(), nullptr, -1.0f};
            fn_710117b08c(self->owner->animation, &query);
            if (query.result)
                reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(request);
        } else {
            request->action = (s64)0x01de35e12d5a4fd8ULL;
        }
    } else if (vertical < 0.0f) {
        request->action = selfMid < edgeMid ? (s64)0xbfc51510f201d16eULL : (s64)0x14c47975425f196fULL;
    } else {
        return false;
    }
    request->insertFlags.bits |= 1;
    *outHandle = (self->handle >> 16) << 16 |
                 (u16)fn_710011884c(reinterpret_cast<UnkPolygon2D*>(polygon), index,
                                    reinterpret_cast<const UnkVec2Result*>(dir));
    return true;
}
