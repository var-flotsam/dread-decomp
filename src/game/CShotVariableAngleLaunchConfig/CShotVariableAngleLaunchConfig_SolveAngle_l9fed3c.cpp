// CShotVariableAngleLaunchConfig's unit: the angle to launch a shot at so that it lands on its target at a given speed.
// Two angles do; of the ones within the limits whose trajectory gets there, it keeps the one that hits closer to the
// target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

class CShotLaunchConfig;
struct UnkVariableAngleConfig_ovb0138;

// What this function works out before it tries the two angles.
struct UnkAngleProblem_l9ff36c {
    const CShotLaunchConfig* config;
    base::math::Vector3 angles;  // 0x8
    f32 min_angle;               // 0x14
    f32 max_angle;               // 0x18
    bool clamps;                 // 0x1c
    f32 speed;                   // 0x20
    f32 gravity;                 // 0x24
    base::math::Vector3 origin;  // 0x28
    base::math::Vector3 target;  // 0x34
    bool must_hit_player;        // 0x40
    bool checks_radius;          // 0x41
    f32 check_radius;            // 0x44
    f32 max_hit_vertical_speed;  // 0x48
    f32 a;                       // 0x4c: of a * x * x + b * x + c, where x is the angle's squared cosine
    f32 b;                       // 0x50
    bool tries_first;            // 0x54: tries the angle's trajectory before the limits too
};
static_assert(__builtin_offsetof(UnkAngleProblem_l9ff36c, tries_first) == 0x54, "layout");

// The angle of one of the equation's roots, whether it is within the limits and whether its trajectory gets there.
void fn_71009ff36c(const UnkAngleProblem_l9ff36c* problem, f32 root, f32* angle, f32* cosine, bool* in_range,
                   bool* reaches, UnkHit_ld5b268* hit, f32* off_middle);

// What a hit's reference points to: the handle of the object that was hit.
struct UnkHitHandle_l9fed3c : base::RefCounted {
    void* target;  // 0x10
};

inline CVector3D Between(const Vector3& from, const Vector3& to) {
    return CVector3D{to.x - from.x, to.y - from.y, to.z - from.z};
}

inline bool HasObject(const UnkHit_ld5b268& hit) {
    return hit.object.ptr && reinterpret_cast<const UnkHitHandle_l9fed3c*>(hit.object.ptr)->target;
}

inline f32 DistanceSqTo(const Vector3& target, const UnkHitVec_ld5b268& point) {
    const f32 x = target.x - point.x;
    const f32 y = target.y - point.y;
    const f32 z = target.z - point.z;
    return x * x + y * y + z * z;
}

bool fn_71009fed3c(UnkVariableAngleConfig_ovb0138* self, const base::math::Vector3* origin, const base::math::Vector3* target, const base::math::Vector3* angles, f32 gravity, f32 speed, void* out_angle, f32 min_angle, f32 max_angle, void* out_hit, bool clamps, bool must_hit_player, bool checks_radius, f32 check_radius, f32 max_hit_vertical_speed) {
    CVector2D flat;
    {
        const CVector3D offset = Between(*origin, *target);
        fn_710007b430(&flat, &offset);
    }
    const CVector3D offset = Between(*origin, *target);
    Vector3 forward(0.0f, 0.0f, 1.0f);
    forward = fn_710007a450(&forward, angles);
    if (!(offset.x * forward.x + offset.y * forward.y + offset.z * forward.z > 0.0f))
        return false;

    // The trajectory's equation at the target, in the angle's squared cosine.
    const f32 a = (flat.x * flat.x + flat.y * flat.y) * 4.0f;
    const f32 speed_sq = speed * speed;
    const f32 b = flat.x * flat.x * 4.0f * (gravity * flat.y / speed_sq - 1.0f);
    const f32 fall = gravity * flat.x * flat.x / speed_sq;
    const f32 c = fall * fall;
    const f32 discriminant = b * b - 4.0f * a * c;
    f32 root;
    if (discriminant < 0.001f) {
        if (!(discriminant > -0.001f))
            return false;
        root = 0.0f;
    } else {
        root = sqrtf(discriminant);
    }

    UnkAngleProblem_l9ff36c problem;
    problem.config = reinterpret_cast<const CShotLaunchConfig*>(self);
    problem.angles = *angles;
    problem.min_angle = min_angle;
    problem.max_angle = max_angle;
    problem.clamps = clamps;
    problem.speed = speed;
    problem.gravity = gravity;
    problem.origin = *origin;
    problem.target = *target;
    problem.must_hit_player = must_hit_player;
    problem.checks_radius = checks_radius;
    problem.check_radius = check_radius;
    problem.max_hit_vertical_speed = max_hit_vertical_speed;
    problem.a = a;
    problem.b = b;
    problem.tries_first = false;
    f32 angle = -1.0f;
    f32 cosine = -1.0f;
    bool in_range = false;
    bool reaches = false;
    UnkHit_ld5b268 hit;
    f32 off_middle = FLT_MAX;
    fn_71009ff36c(&problem, -root, &angle, &cosine, &in_range, &reaches, &hit, &off_middle);
    bool found = in_range && reaches;
    f32 miss = reaches ? 0.0f : FLT_MAX;
    if (HasObject(hit))
        miss = DistanceSqTo(*target, hit.point);
    *static_cast<f32*>(out_angle) = angle;
    *static_cast<UnkHit_ld5b268*>(out_hit) = hit;

    if (!IsNear(root, 0.0f)) {
        f32 other_angle = -1.0f;
        f32 other_cosine = -1.0f;
        bool other_in_range = false;
        bool other_reaches = false;
        UnkHit_ld5b268 other_hit;
        f32 other_off_middle = FLT_MAX;
        fn_71009ff36c(&problem, root, &other_angle, &other_cosine, &other_in_range, &other_reaches, &other_hit,
                      &other_off_middle);
        const bool other_found = other_in_range && other_reaches;
        f32 other_miss = other_reaches ? 0.0f : FLT_MAX;
        if (HasObject(other_hit))
            other_miss = DistanceSqTo(*target, other_hit.point);
        if ((other_found && !found) || (found == other_found && other_miss < miss)) {
            *static_cast<f32*>(out_angle) = other_angle;
            *static_cast<UnkHit_ld5b268*>(out_hit) = other_hit;
            found = other_found;
        }
    }
    return found;
}
