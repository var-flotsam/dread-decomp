#pragma once

// What a launch configuration works out for a shot (the names are inferred: no RTTI, reflected type or string names
// the type), 0x98 bytes: CShotComponent keeps the best one at +0x58. fn_71009f9d8c builds an empty one, fn_71009f9dc0
// empties it, CShotLaunchConfig_SetUpLaunch (fn_71009fa098) stores what the shot was asked with, and the set-ups of the
// two derived configurations (fn_71009feb78, fn_71009ffc90) work out the angle and the speed and try the trajectory.
// fn_71009f9ea8 tells which of two is the better shot: one whose trajectory was found first, then by how close each
// ends to its target, then the newer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CollisionHit.h"
#include "types.h"

class CShotLaunchConfig;

struct ShotLaunch {
    base::math::CVector3D angles;     // 0x0: which way the shooter faces; the sign of y gives the side the shot goes to
    base::math::CVector3D origin;     // 0xc: where the shot starts
    base::math::CVector3D target;     // 0x18: where it is to land
    f32 angle;                        // 0x24: the launch angle over the horizontal, in radians
    f32 speed;                        // 0x28: the launch speed, -1 in an empty one
    f32 gravity;                      // 0x2c: the gravity the shot falls with, -1 in an empty one
    bool must_hit_player;             // 0x30: the trajectory (fn_71009fa164) is tried against the player too, and is no good when it hits another
    bool checks_radius;               // 0x31: the trajectory is tried with check_radius instead of as a line
    f32 check_radius;                 // 0x34: fBallTrajectoryCheckRadius of the attack that asks; -1 in an empty one
    u32 frame;                        // 0x38: the frame it was set up in (g_unk_7101d58e48)
    const CShotLaunchConfig* config;  // 0x40: the configuration that worked it out
    bool found;                       // 0x48: whether the configuration found a trajectory
    CollisionHit hit;                 // 0x50: what the trajectory ends at, or its target when nothing is in the way
};
static_assert(sizeof(ShotLaunch) == 0x98, "ShotLaunch layout");

// A function asked which of two launches to keep, with the context it was given: true for the first.
struct ShotLaunchChooser {
    void* context;
    bool (*fn)(void* context, const ShotLaunch* first, const ShotLaunch* second, void* entity);
};
static_assert(sizeof(ShotLaunchChooser) == 0x10, "ShotLaunchChooser layout");
