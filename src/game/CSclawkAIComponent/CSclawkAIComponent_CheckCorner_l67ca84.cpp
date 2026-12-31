// CSclawkAIComponent's unit (tools/tu_map.py unit 1005): looks along the path the enemy walks, both ways, for
// a corner within reach and says which side it turns to (1 or 2, 3 past the path's end); 0 when the way is
// straight, after noting whether the floor's normal changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/GetPathSegmentEntryOrFallback.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkSclawkAIComponent.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using polygon_edges::EdgeCount;

// The enemy movement as this reads it: where it is on the path, and the two ways it faces.
struct UnkSclawkMovement_l67ca84 {
    u8 pad_0x0[0x971];
    u8 field_0x971;
    u8 pad_0x972[0x2];
    CVector2D pos;  // 0x974
    u8 pad_0x97c[0x8];
    u32 edge;  // 0x984
    u8 pad_0x988[0x8];
    bool field_0x990;
    u8 pad_0x991[0x4b];
    CVector2D dir;   // 0x9dc
    CVector2D side;  // 0x9e4
    u8 pad_0x9ec[0x20];
    u8 field_0xa0c;

    bool IsReversed() const { return (field_0xa0c != 0) != (field_0x971 != 0); }
    // The edge after the one it is on, round to the first past the last.
    u32 NextEdge(const UnkPolygon2D* path) const { return edge == EdgeCount(path) - 1 ? 0 : edge + 1; }
};
static_assert(__builtin_offsetof(UnkSclawkMovement_l67ca84, field_0xa0c) == 0xa0c, "layout");

// The normal of the edge the enemy was last on (+0x146e4 of the component).
struct UnkSclawkFloor_l67ca84 {
    CVector2D normal;
    bool changed;
    bool pending;
};

static inline bool IsNear(f32 a, f32 b, f32 eps) {
    return a - eps <= b && a + eps >= b;
}

inline f32 Distance_l67ca84(const CVector2D& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

// A 2D value copied member by member.
struct UnkSclawkPoint_l67ca84 {
    f32 x;
    f32 y;

    explicit UnkSclawkPoint_l67ca84(const CVector2D& v) : x(v.x), y(v.y) {}
    UnkSclawkPoint_l67ca84(const UnkSclawkPoint_l67ca84& o) : x(o.x), y(o.y) {}
};

static inline base::math::Vector3 PositionOf(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline UnkSegment2D EdgeAt(const UnkPolygon2D* path, u32 i) {
    const UnkPolygonVertex* vertices = path->vertices;
    return UnkSegment2D(vertices[i].pos, path->count - 1 == i ? vertices[0].pos : vertices[i + 1].pos);
}

u32 fn_710067ca84(UnkSclawkAIComponent* self) {
    auto* movement = static_cast<UnkSclawkMovement_l67ca84*>(self->owner->field_0x218);
    if (fn_71010cc3a4(movement) != 1 || movement->field_0x990)
        return 1;

    UnkPolygon2D* path = &self->path;
    {
        u32 edge = movement->edge;
        u32 next;
        if (movement->IsReversed()) {
            if (edge != 0)
                next = edge - 1;
            else
                next = EdgeCount(path) - 1;
        } else {
            next = movement->NextEdge(path);
        }
        UnkSegment2D here = EdgeAt(path, edge);
        UnkSegment2D ahead = EdgeAt(path, next);
        UnkVec2Result normal = fn_7100125e78(&here);
        UnkVec2Result nextNormal = fn_7100125e78(&ahead);
        f32 bend = normal.x * nextNormal.x + normal.y * nextNormal.y;
        CVector2D facing;
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        base::math::Vector3 axis(m.m[2], m.m[6], m.m[10]);
        fn_710007b430(&facing, reinterpret_cast<const CVector3D*>(&axis));
        // At a right angle that turns against the way the enemy faces, close to the corner.
        if (IsNear(bend, 0.0f, 0.001f) && facing.x * nextNormal.x + facing.y * nextNormal.y < 0.0f) {
            const UnkSclawkPoint_l67ca84 corner =
                movement->IsReversed() ? UnkSclawkPoint_l67ca84(ahead.end) : UnkSclawkPoint_l67ca84(ahead.start);
            const base::math::Vector3 position = PositionOf(self->owner);
            if ((corner.x - position.x) * (corner.x - position.x) + (corner.y - position.y) * (corner.y - position.y) +
                    (0.0f - position.z) * (0.0f - position.z) < 10000.0f)
                return 1;
        }
    }

    auto* floor = reinterpret_cast<UnkSclawkFloor_l67ca84*>(self->pad_0x146e4);
    for (u32 way = 0; way != 2; way++) {
        fn_71010cc3a4(movement);
        bool forward = way == 1;
        u32 edge = movement->edge;
        f32 reach = forward != !movement->IsReversed() ? 300.0f : 50.0f;
        CVector2D dir = movement->dir;
        CVector2D side = movement->side;
        CVector2D pos = movement->pos;
        s32 step = forward ? 1 : -1;
        do {
            UnkSegment2D seg = EdgeAt(path, edge);
            if (Distance_l67ca84(way == 0 ? seg.start : seg.end, pos) >= reach)
                break;
            edge += step;
            if (fn_710035e53c(reinterpret_cast<char*>(path))) {
                if (edge >= EdgeCount(path))
                    edge = forward ? 0 : EdgeCount(path) - 1;
            }
            if (edge >= EdgeCount(path))
                return 3;
            UnkSegment2D next = EdgeAt(path, edge);
            CVector2D corner = way == 0 ? next.start : next.end;
            f32 moved = Distance_l67ca84(corner, pos);
            pos = corner;
            f32 dx = next.end.x - next.start.x;
            f32 dy = next.end.y - next.start.y;
            f32 len = sqrtf(dx * dx + dy * dy);
            if (len != 0.0f) {
                f32 inv = 1.0f / len;
                dx *= inv;
                dy *= inv;
            }
            if (!(fabsf(dir.x * dx + dir.y * dy) > 0.9f)) {
                f32 turn = side.x * dx + side.y * dy;
                u32 result = turn < 0.0f ? 2 : 1;
                if (forward)
                    result = turn > 0.0f ? 2 : 1;
                return result;
            }
            reach -= moved;
        } while (reach > 0.0f);
    }

    UnkSegment2D seg = EdgeAt(path, movement->edge);
    bool same;
    {
        UnkVec2Result normal = fn_7100125e78(&seg);
        same = IsNear(normal.x, floor->normal.x, 0.1f) && IsNear(normal.y, floor->normal.y, 0.1f);
    }
    bool changed;
    if (!same || (IsNear(g_unk_7101647780.x, floor->normal.x, 0.1f) &&
                  IsNear(g_unk_7101647780.y, floor->normal.y, 0.1f))) {
        UnkVec2Result normal = fn_7100125e78(&seg);
        floor->normal.x = normal.x;
        floor->normal.y = normal.y;
        changed = true;
    } else {
        changed = floor->pending;
        if (changed)
            floor->pending = false;
    }
    floor->changed = changed;
    return 0;
}
