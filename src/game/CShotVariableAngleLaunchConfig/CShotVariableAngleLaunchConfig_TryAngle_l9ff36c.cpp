// CShotVariableAngleLaunchConfig's unit: one of the two launch angles that reach a shot's target, from a root of the
// equation in the angle's squared cosine: how far it is from the middle of the limits, whether it lies between them
// (or is brought between them) and whether its trajectory gets there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "types.h"

class CShotLaunchConfig;

// What fn_71009fed3c works out before it tries the two angles.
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

struct UnkLaunchHit_l9fa164;  // the hit, as a CollisionHit and as the sweep's hit
// Follows a shot's trajectory to what it hits; whether it gets to the target.
bool fn_71009fa164(const CShotLaunchConfig* config, const base::math::Vector3* angles, const base::math::Vector3* origin,
                   const base::math::Vector3* target, bool must_hit_player, bool checks_radius, UnkLaunchHit_l9fa164* hit,
                   bool a7, f32 angle, f32 speed, f32 gravity, f32 check_radius, f32 max_hit_vertical_speed);

static inline bool Reaches(const CShotLaunchConfig* config, const UnkAngleProblem_l9ff36c& problem, f32 angle,
                           UnkHit_ld5b268* hit) {
    return fn_71009fa164(config, &problem.angles, &problem.origin, &problem.target, problem.must_hit_player,
                         problem.checks_radius, reinterpret_cast<UnkLaunchHit_l9fa164*>(hit), false, angle,
                         problem.speed, problem.gravity, problem.check_radius, problem.max_hit_vertical_speed);
}

inline f32 ClampAngle_l9ff36c(const f32& angle, const f32& lo, const f32& hi) {
    return !(angle <= lo) ? (angle >= hi ? hi : angle) : lo;
}

// NON_MATCHING(minor): the angle and in_range pointers are in each other's registers.
void fn_71009ff36c(const UnkAngleProblem_l9ff36c* problem, f32 root, f32* angle, f32* cosine, bool* in_range,
                   bool* reaches, UnkHit_ld5b268* hit, f32* off_middle) {
    const CShotLaunchConfig* config = problem->config;
    *cosine = sqrtf((-problem->b - root) / (2.0f * problem->a));
    *angle = acosf(*cosine);
    *off_middle = fabsf((problem->min_angle + problem->max_angle) * 0.5f - *angle);
    if (problem->tries_first) {
        UnkHit_ld5b268 first_hit;
        Reaches(config, *problem, *angle, &first_hit);
    }
    if (problem->clamps)
        *angle = ClampAngle_l9ff36c(*angle, problem->min_angle, problem->max_angle);
    *in_range = (*angle >= problem->min_angle) & (*angle <= problem->max_angle);
    *reaches = Reaches(config, *problem, *angle, hit);
}
