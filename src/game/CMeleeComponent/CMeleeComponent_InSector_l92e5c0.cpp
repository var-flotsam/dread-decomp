// CMeleeComponent's unit: whether the direction from one point to another (in the XY plane) lies in the
// sector a fixed side vector swept about Z bounds, mirrored when the facing points down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164b278;

// The Z component of a x b.
static inline f32 CrossZ_l92e5c0(const Vector3& a, const Vector3& b) {
    return a.x * b.y - a.y * b.x;
}

bool fn_710092e5c0(const Vector3& origin, const Vector3& facing, const Vector3& target, bool clamp, f32 scale) {
    Vector3 delta(target.x - origin.x, target.y - origin.y, 0.0f);
    Vector3 dir = Normalized(delta);
    Vector3 side(0.884489238f, 0.466560543f, 0.0f);
    if (facing.y < 0.0f)
        side.x = -side.x;
    Vector3 swept = RotateVec3AboutZ(side, facing.y < 0.0f ? -2.07079649f : 2.07079649f);
    const Vector3 limit(0.0f, -0.9999f, 0.0f);
    const Vector3 swept_dir = Normalized(swept);
    const f32 along_x = swept_dir.x * limit.x;
    f32 cosine = along_x + swept_dir.y * limit.y + swept_dir.z * limit.z;
    cosine = !(cosine >= 1.0f) ? cosine : 1.0f;
    Vector3 local = dir;
    cosine = !(cosine < -1.0f) ? cosine : -1.0f;
    f32 angle = scale * (6.28318548f - acosf(cosine));
    if (clamp)
        angle = angle < 3.14159274f ? angle : 3.14159274f;
    Vector3 bound = RotateVec3AboutZ(g_unk_710164b278, angle);
    const f32 facing_y = facing.y;
    const f32 edge_x = bound.x;
    const Vector3 down(0.0f, -1.0f, 0.0f);
    if (facing_y < 0.0f) {
        bound.x = -bound.x;
        local.x = -local.x;
    }
    const Vector3 edge(edge_x, bound.y, bound.z);
    const bool edge_ahead = CrossZ_l92e5c0(down, edge) >= 0.0f;
    if (!edge_ahead) {
        if (CrossZ_l92e5c0(edge, local) >= 0.0f && CrossZ_l92e5c0(local, down) >= 0.0f)
            return false;
    } else {
        if (!(CrossZ_l92e5c0(down, local) >= 0.0f) || !(CrossZ_l92e5c0(local, edge) >= 0.0f))
            return false;
    }
    if (clamp && !(Dot(dir, Vector3(facing.y < 0.0f ? -1.0f : 1.0f, 0.0f, 0.0f)) >= 0.0f))
        return false;
    return true;
}
