// behaviortree::CIsOnPathEdge's unit: whether the owner, moving along its path, is within the condition's
// distance of the path's last point (going forwards) or of its first (going backwards).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CEnemyMovement.h"
#include "game/UnkPolygonEdges.h"
#include "types.h"

using base::math::CVector2D;
using base::reflection::ReflectedObject;

struct UnkEdgePath_l3a2508 {
    u8 pad_0x0[0x68];
    UnkPolygon2D polygon;  // 0x68
};

struct UnkEdgeMovement_l3a2508 : ReflectedObject {
    u8 pad_0x8[0xf1];
    bool field_0xf9;
    bool field_0xfa;
    u8 pad_0xfb[0x879];
    CVector2D position;  // 0x974
    u8 pad_0x97c[8];
    u32 edge;  // 0x984
    u8 pad_0x988[0x18];
    CVector2D edge_start;  // 0x9a0
    CVector2D edge_end;    // 0x9a8
};
static_assert(__builtin_offsetof(UnkEdgeMovement_l3a2508, position) == 0x974, "layout");
static_assert(__builtin_offsetof(UnkEdgeMovement_l3a2508, edge_end) == 0x9a8, "layout");

struct UnkEdgeOwner_l3a2508 {
    u8 pad_0x0[0x1f0];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    UnkEdgePath_l3a2508* path;  // 0x240
};

struct UnkIsOnPathEdge_l3a2508 {
    u8 pad_0x0[0x18];
    UnkEdgeOwner_l3a2508* owner;  // 0x18
    u8 pad_0x20[0x18];
    u8 forward;    // 0x38
    f32 distance;  // 0x3c
};

static inline f32 Distance(const CVector2D& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

// The polygon's edge from point `i` to the next one.
static inline UnkSegment2D EdgeFrom(const UnkPolygon2D& polygon, u32 i) {
    const UnkPolygonVertex* v = polygon.vertices;
    return UnkSegment2D(v[i].pos, (polygon.count - 1 == i ? v[0] : v[i + 1]).pos);
}

bool fn_71003a2508(UnkIsOnPathEdge_l3a2508* self) {
    UnkEdgeMovement_l3a2508* movement = static_cast<UnkEdgeMovement_l3a2508*>(self->owner->movement);
    if (movement && !fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()))
        movement = nullptr;
    if (fn_71010cc3a4(movement) != 1 || movement->field_0xf9 || movement->field_0xfa)
        return false;

    const UnkPolygon2D& polygon = self->owner->path->polygon;
    u32 edges = polygon_edges::EdgeCount(&polygon);
    if (edges == 0)
        return true;

    u32 edge = movement->edge;
    CVector2D position = movement->position;
    const CVector2D& end = self->forward ? movement->edge_end : movement->edge_start;
    f32 distance = Distance(position, end);
    bool atLastEdge = edge == (self->forward ? edges - 1 : 0);
    bool inRange = distance < self->distance;
    for (;;) {
        if (atLastEdge | !inRange)
            return atLastEdge & inRange;
        edge += self->forward ? 1 : -1;
        UnkSegment2D segment = EdgeFrom(polygon, edge);
        distance += fn_7100125fbc(&segment);
        atLastEdge = edge == (self->forward ? edges - 1 : 0);
        inRange = distance < self->distance;
    }
}
