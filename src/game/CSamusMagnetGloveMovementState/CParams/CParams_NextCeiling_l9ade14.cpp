// CSamusMagnetGloveMovementState::CParams unit (tools/tu_map.py unit 1466): takes the platform's edge next to the one
// Samus holds, along a direction, picks the action for moving onto it when it faces down (flat or slanted), and gives
// the edge's handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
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

struct UnkMagnetPolygon_l9ade14 {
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

struct UnkMagnetCollection_l9ade14 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetType();
    u8 pad_0x8[0xa0];
    u8 polygons[1];  // 0xa8
};

struct UnkMagnetShape_l9ade14 {
    u8 pad_0x0[0x158];
    UnkMagnetCollection_l9ade14* collection;
};

struct UnkMagnetFloor_l9ade14 {
    u8 pad_0x0[0x10];
    UnkMagnetShape_l9ade14* shape;
};

struct UnkMagnetState_l9ade14 {
    u8 pad_0x0[0x1d0];
    CVector2D start;  // 0x1d0
    CVector2D end;    // 0x1d8
    u8 pad_0x1e0[4];
    u32 handle;  // 0x1e4: polygon index in the high half, edge index in the low one
    u8 pad_0x1e8[8];
    UnkMagnetFloor_l9ade14* floor;  // 0x1f0
};

// The request to act on the next surface, an ActionInsertRequest to the callers.
struct UnkMagnetSurface_l9ade14 {
    s64 action;
    u8 pad_0x8[0x1c];
    u32 flags;  // 0x24
};

static inline f32 Dot(const UnkVec2Result& v, f32 x, f32 y) {
    return v.x * x + v.y * y;
}

static inline bool Near(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

bool fn_71009ade14(UnkMagnetState_l9ade14* self, const CVector2D* dir, UnkMagnetSurface_l9ade14* surface,
                   u32* outHandle) {
    UnkMagnetCollection_l9ade14* collection = self->floor->shape->collection;
    UnkMagnetCollection_l9ade14* polygons = collection && collection->GetType() == 16 ? collection : nullptr;
    UnkMagnetPolygon_l9ade14* polygon = reinterpret_cast<UnkMagnetPolygon_l9ade14*>(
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

    f32 vertical = Dot(fn_7100125e78(&seg), 0.0f, 1.0f);
    if (vertical >= 0.0f)
        return false;

    f32 selfMid = (self->start.y + self->end.y) * 0.5f;
    f32 segMid = (seg.start.y + seg.end.y) * 0.5f;
    if (Near(vertical, -1.0f))
        surface->action = selfMid < segMid ? (s64)0xcd689c62224cd1f9ULL : (s64)0x022b946302af74ceULL;
    else
        surface->action = selfMid < segMid ? (s64)0x794c92cd300789fbULL : (s64)0xdf6388e1f98e5a60ULL;
    surface->flags |= 1;
    *outHandle = (self->handle >> 16) << 16 |
                 (u16)fn_710011884c(reinterpret_cast<UnkPolygon2D*>(polygon), index,
                                    reinterpret_cast<const UnkVec2Result*>(dir));
    return true;
}
