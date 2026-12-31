// CShotVariableAngleLaunchConfig's unit: one of the two launch angles that reach a shot's target, from a root of the
// equation in the angle's squared cosine: how far it is from the middle of the limits, whether it lies between them
// (or is brought between them) and whether its trajectory gets there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkAngleBlock_71009fed3c.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "types.h"

struct UnkAngleProblem_l9ff36c;

struct UnkLaunchHit_l9fa164;  // the hit, as a CollisionHit and as the sweep's hit
// Follows a shot's trajectory to what it hits; whether it gets to the target.
bool fn_71009fa164(const CShotLaunchConfig* config, const base::math::Vector3* angles, f32 angle, f32 speed,
                   f32 gravity, const base::math::Vector3* origin, const base::math::Vector3* target,
                   bool must_hit_player, bool checks_radius, f32 check_radius, f32 max_hit_vertical_speed,
                   UnkLaunchHit_l9fa164* hit, bool a7);

static inline bool Reaches(const CShotLaunchConfig* config, const UnkAngleBlock_71009fed3c& problem, f32 angle,
                           UnkHit_ld5b268* hit) {
    return fn_71009fa164(config, &problem.field_0x8, angle, problem.field_0x20, problem.field_0x24,
                         &problem.field_0x28, &problem.field_0x34, problem.field_0x40, problem.field_0x41,
                         problem.field_0x44, problem.field_0x48, reinterpret_cast<UnkLaunchHit_l9fa164*>(hit), false);
}

inline f32 ClampAngle_l9ff36c(const f32& angle, const f32& lo, const f32& hi) {
    return !(angle <= lo) ? (angle >= hi ? hi : angle) : lo;
}

// NON_MATCHING(minor): the angle and in_range pointers are in each other's registers.
void fn_71009ff36c(const UnkAngleProblem_l9ff36c* p0, f32 root, f32* angle, f32* cosine, bool* in_range,
                   bool* reaches, UnkHit_ld5b268* hit, f32* off_middle) {
    const auto* problem = reinterpret_cast<const UnkAngleBlock_71009fed3c*>(p0);
    const CShotLaunchConfig* config = problem->config;
    *cosine = sqrtf((-problem->b - root) / (2.0f * problem->a));
    *angle = acosf(*cosine);
    *off_middle = fabsf((problem->min_angle + problem->max_angle) * 0.5f - *angle);
    if (problem->field_0x54) {
        UnkHit_ld5b268 first_hit;
        Reaches(config, *problem, *angle, &first_hit);
    }
    if (problem->field_0x1c)
        *angle = ClampAngle_l9ff36c(*angle, problem->min_angle, problem->max_angle);
    *in_range = (*angle >= problem->min_angle) & (*angle <= problem->max_angle);
    *reaches = Reaches(config, *problem, *angle, hit);
}
