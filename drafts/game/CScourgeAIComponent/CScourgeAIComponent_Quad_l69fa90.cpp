// CScourgeAIComponent's unit: builds a four-corner outline from a center, a direction rotated by a
// signed angle, and two extents. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

static inline void AddCorner(UnkTileOutline* out, UnkTilePoint& point, f32 x, f32 y) {
    point.x = x;
    point.y = y;
    point.z = 0.0f;
    fn_7100118b94(out, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

static inline UnkVec2Result TurnedDirection(const CVector3D* v, f32 angle) {
    CVector2D dir;
    fn_710007b430(&dir, v);
    return RotateVec2ByAngle(*reinterpret_cast<const UnkVec2Result*>(&dir), angle);
}

void fn_710069fa90(void* self, f32 angle, f32 length, f32 width, const CVector3D* center, const CVector3D* from,
                   const CVector3D* to, UnkTileOutline* out) {
    f32 cross = from->x * to->y - from->y * to->x;
    f32 sign = cross < 0.0f ? -1.0f : 1.0f;
    CVector2D c;
    UnkVec2Result rot = TurnedDirection(from, sign * angle * 0.017453292f);
    fn_710007b430(&c, center);
    UnkTilePoint point;
    f32 nx = rot.y * -0.5f * width;
    f32 ny = rot.x * 0.5f * width;
    f32 mx = rot.x * length + c.x;
    f32 my = rot.y * length + c.y;
    out->field_0x28 = 0.0f;
    out->points.capacity = 0;
    out->field_0x2c = false;
    out->field_0x2d = true;
    AddCorner(out, point, c.x + nx, ny + c.y);
    AddCorner(out, point, c.x - nx, c.y - ny);
    AddCorner(out, point, mx - nx, my - ny);
    AddCorner(out, point, mx + nx, ny + my);
    fn_7100119f98(out, true);
}
