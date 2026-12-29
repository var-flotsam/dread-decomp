// querysystem::CIsInNavigablePathFilter's unit (tools/tu_map.py, unit 385): whether the filter rejects a
// candidate: always when the actor has no AI component (+0x240) or its path (+0x68) is not in use; otherwise
// when the candidate's position, projected to 2D, is at a squared distance above 0.1 from the path's nearest edge
// (fn_7100117ba0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

static inline u32 EdgeCount(const UnkPolygon2D& path) { return path.count - (!path.closed & (path.count != 0)); }

struct UnkNavAI_ovb0128 {
    u8 pad_0x0[0x68];
    UnkPolygon2D path;  // 0x68
};

struct UnkNavActor_ovb0128 {
    u8 pad_0x0[0x240];
    UnkNavAI_ovb0128* ai;  // 0x240
};

struct UnkNavCandidate_ovb0128 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

bool fn_71002c1e84(void* self, UnkNavActor_ovb0128* actor, UnkNavCandidate_ovb0128* candidate) {
    UnkNavAI_ovb0128* ai = actor->ai;
    if (!ai)
        return true;
    const UnkPolygon2D* path = &ai->path;
    if (EdgeCount(*path) == 0)
        return true;
    s32 edge;
    f32 t;
    f32 distance;
    CVector2D point;
    f32 x = candidate->x;
    f32 y = candidate->y;
    f32 z = candidate->z;
    CVector3D pos = {x, y, z};
    fn_710007b430(&point, &pos);
    fn_7100117ba0(path, &point, &edge, &t, nullptr, &distance, false,
                  UnkPointFilter(), UnkEdgeVisitor());
    return !(distance - 0.1f <= 0.0f) | !(distance + 0.1f >= 0.0f);
}
