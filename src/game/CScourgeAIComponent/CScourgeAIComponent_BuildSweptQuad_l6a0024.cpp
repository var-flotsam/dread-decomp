// CScourgeAIComponent's unit (tools/tu_map.py unit 1035): fills an outline with the quad swept from `origin`
// along `dir` turned by `angle` degrees (towards `ref`'s side) for `length`, its two sides as wide as the two
// limits picked by `mode`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkVec3_71003e6530;
struct UnkScourgeAI_l69b410;

struct UnkScourgeLimits_l6a0024 {
    u8 pad_0x0[0x65c];
    f32 left;   // 0x65c
    f32 right;  // 0x660
};

struct UnkScourgeAI_l6a0024 {
    u8 pad_0x0[0x14738];
    UnkScourgeLimits_l6a0024* limits;  // 0x14738
};

static inline void AddPoint_l6a0024(UnkTileOutline* outline, CVector3D& point, f32 x, f32 y) {
    point.x = x;
    point.y = y;
    point.z = 0.0f;
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// `dir` in the plane, turned by `degrees` (the other way when `cross` is negative).
static inline UnkVec2Result Turned_l6a0024(const Vector3& dir, f32 cross, f32 degrees) {
    CVector2D flat;
    fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&dir));
    f32 sign = cross < 0.0f ? -1.0f : 1.0f;
    return RotateVec2ByAngle(reinterpret_cast<const UnkVec2Result&>(flat), sign * degrees * 0.017453292f);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71006a0024(UnkScourgeAI_l69b410* ai, f32 angle, f32 length, s32 mode, const Vector3& origin,
                   const Vector3& dir, const Vector3& ref, UnkTileOutline* outline) {
    outline->points.count = 0;
    outline->field_0x28 = 0.0f;
    outline->field_0x2c = false;
    outline->field_0x2d = true;

    UnkScourgeLimits_l6a0024* limits = reinterpret_cast<UnkScourgeAI_l6a0024*>(ai)->limits;
    if (!limits)
        return false;
    const f32* first;
    const f32* second;
    if (mode == 0) {
        first = &limits->left;
        second = &limits->right;
    } else if (mode == 1) {
        first = &limits->right;
        second = &limits->left;
    } else {
        return false;
    }
    f32 a = *first;
    f32 b = *second;
    if (!(a > -1.0f && b > -1.0f))
        return false;

    // Positive when `ref` is to the left of `dir`.
    f32 dir_y = dir.y;
    f32 cross = ref.y * dir.x - dir_y * ref.x;
    UnkVec2Result r = Turned_l6a0024(dir, cross, angle);
    f32 far = cross < 0.0f ? a : b;
    f32 near = cross < 0.0f ? b : a;
    CVector2D p;
    fn_710007b430(&p, reinterpret_cast<const CVector3D*>(&origin));
    CVector3D point;

    CVector2D forward = {r.x * length, r.y * length};
    CVector2D end = {forward.x + p.x, forward.y + p.y};
    CVector2D normal = {-r.y, r.x};
    f32 x0 = p.x + near * normal.x, y0 = p.y + near * normal.y;
    f32 x1 = p.x - far * normal.x, y1 = p.y - far * normal.y;
    f32 x3 = end.x + near * normal.x, y3 = end.y + near * normal.y;
    f32 x2 = end.x - far * normal.x, y2 = end.y - far * normal.y;
    AddPoint_l6a0024(outline, point, x0, y0);
    AddPoint_l6a0024(outline, point, x1, y1);
    AddPoint_l6a0024(outline, point, x2, y2);
    AddPoint_l6a0024(outline, point, x3, y3);
    AddPoint_l6a0024(outline, point, x0, y0);
    fn_7100119f98(outline, true);
    return true;
}
