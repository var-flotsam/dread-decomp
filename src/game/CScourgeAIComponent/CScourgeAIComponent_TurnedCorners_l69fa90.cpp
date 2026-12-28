// CScourgeAIComponent's unit: the four corners of a rectangle that starts at a center and reaches
// along a direction turned by a signed angle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

static inline void AddPoint(UnkTileOutline* out, UnkTilePoint& point, f32 x, f32 y) {
    point.x = x;
    point.y = y;
    point.z = 0.0f;
    fn_7100118b94(out, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

static inline UnkVec2Result TurnedDirection(const CVector3D* v, f32 cross, f32 angle) {
    CVector2D dir;
    fn_710007b430(&dir, v);
    angle = (cross < 0.0f ? -1.0f : 1.0f) * angle;
    return RotateVec2ByAngle(*reinterpret_cast<const UnkVec2Result*>(&dir), angle * 0.017453292f);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710069fa90(void* self, const CVector3D* center, const CVector3D* from, const CVector3D* to,
                   UnkTileOutline* out, f32 angle, f32 length, f32 width) {
    f32 from_y = from->y, to_y = to->y;
    f32 from_x = from->x, to_x = to->x;
    UnkVec2Result rot = TurnedDirection(from, to_y * from_x - from_y * to_x, angle);
    CVector2D c;
    fn_710007b430(&c, center);
    UnkTilePoint point;
    f32 mx = rot.x * length + c.x;
    f32 my = rot.y * length + c.y;
    f32 nx = rot.y * -0.5f * width;
    f32 ny = rot.x * 0.5f * width;
    f32 x0 = c.x + nx, y0 = ny + c.y;
    f32 x1 = c.x - nx, y1 = c.y - ny;
    f32 x3 = mx + nx, y3 = ny + my;
    f32 x2 = mx - nx, y2 = my - ny;
    out->points.Clear();
    out->field_0x28 = 0.0f;
    out->field_0x2c = false;
    out->field_0x2d = true;
    AddPoint(out, point, x0, y0);
    AddPoint(out, point, x1, y1);
    AddPoint(out, point, x2, y2);
    AddPoint(out, point, x3, y3);
    fn_7100119f98(out, true);
}
