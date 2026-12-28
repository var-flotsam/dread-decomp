// CSamusMagnetGloveMovementState::CParams unit (tools/tu_map.py unit 1466): takes the platform's edge next to the one
// Samus holds, along a direction, picks the action for moving onto it when it is a wall or a ceiling, and gives the
// edge's handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// As its definition (src/game/UnkTU108/fn_71001186d8.cpp) has it.
struct UnkPolygon108;
// As its definition (src/game/UnkTU108/UnkTU108_Polygon_ovb0178.cpp) has it.
struct UnkPolygon2D;
u32 fn_710011884c(UnkPolygon2D* polygon, u32 vertex, const UnkVec2Result* dir);

namespace {

struct UnkMagnetPolygon_l9ae460 {
    CVector3D* vertices;
    u32 count;
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    u32 EdgeCount() const { return count - (!closed & (count != 0)); }

    UnkSegment2D Edge(u32 i) const {
        const CVector3D* cur = &vertices[i];
        const CVector3D* next = count - 1 == i ? vertices : &vertices[i + 1];
        return UnkSegment2D(*reinterpret_cast<const CVector2D*>(cur), *reinterpret_cast<const CVector2D*>(next));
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

struct UnkMagnetCollection_l9ae460 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetType();
    u8 pad_0x8[0xa0];
    u8 polygons[1];  // 0xa8
};

struct UnkMagnetShape_l9ae460 {
    u8 pad_0x0[0x158];
    UnkMagnetCollection_l9ae460* collection;
};

struct UnkMagnetFloor_l9ae460 {
    u8 pad_0x0[0x10];
    UnkMagnetShape_l9ae460* shape;
};

struct UnkMagnetState_l9ae460 {
    u8 pad_0x0[0x1d0];
    CVector2D start;  // 0x1d0
    CVector2D end;    // 0x1d8
    u8 pad_0x1e0[4];
    u32 handle;  // 0x1e4: polygon index in the high half, edge index in the low one
    u8 pad_0x1e8[8];
    UnkMagnetFloor_l9ae460* floor;  // 0x1f0
};

static inline f32 Dot(const UnkVec2Result& v, f32 x, f32 y) {
    return v.x * x + v.y * y;
}

static inline bool Near(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

bool fn_71009ae460(UnkMagnetState_l9ae460* self, const CVector2D* dir, ActionInsertRequest* request, u32* outHandle) {
    UnkMagnetCollection_l9ae460* collection = self->floor->shape->collection;
    UnkMagnetCollection_l9ae460* polygons = collection && collection->GetType() == 16 ? collection : nullptr;
    UnkMagnetPolygon_l9ae460* polygon = reinterpret_cast<UnkMagnetPolygon_l9ae460*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons->polygons), self->handle));
    u32 index = (u16)self->handle;

    UnkSegment2D seg;
    seg.start.x = 0.0f;
    seg.start.y = 0.0f;
    seg.end.x = 0.0f;
    seg.end.y = 0.0f;
    seg.field_0x10 = -1.0f;

    u32 side = fn_71001186d8(reinterpret_cast<const UnkPolygon108*>(polygon), index, dir);
    if (side == 0 || side == 2) {
        UnkSegment2D next = polygon->NextEdge(index);
        fn_7100125b44(&seg, &next);
    } else {
        UnkSegment2D prev = polygon->PrevEdge(index);
        fn_7100125b44(&seg, &prev);
    }

    if (fn_7100125fbc(&seg) == 0.0f)
        return false;

    f32 horizontal = Dot(fn_7100125e78(&seg), 1.0f, 0.0f);
    f32 vertical = Dot(fn_7100125e78(&seg), 0.0f, 1.0f);
    f32 selfMid = (self->start.y + self->end.y) * 0.5f;
    f32 segMid = (seg.start.y + seg.end.y) * 0.5f;

    if (fabsf(horizontal) >= 0.98f)
        request->action = selfMid < segMid ? (s64)0xe835415eb544a159ULL : (s64)0x03ab8772ae7592d3ULL;
    else if (Near(vertical, -1.0f))
        request->action = selfMid < segMid ? (s64)0x34302409fc6c6e96ULL : (s64)0x6bcd0170f93280f3ULL;
    else
        return false;
    request->insertFlags.bits |= 1;
    *outHandle = (self->handle >> 16) << 16 |
                 (u16)fn_710011884c(reinterpret_cast<UnkPolygon2D*>(polygon), index,
                                    reinterpret_cast<const UnkVec2Result*>(dir));
    return true;
}
