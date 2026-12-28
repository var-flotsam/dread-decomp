// CFulmiteBellyMineAIComponent's unit: starts a launch from a hit message: records its 2D direction,
// builds a push from the owner's velocity turned against the hit normal, clamps and scales it, then
// sends an event.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CFulmiteBellyMineAIComponent.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkBellyMineOwner_l57e5cc {
    u8 pad_0x0[0x1d8];
    CVector3D velocity;  // 0x1d8
};

struct UnkBellyMineTuning_l57e5cc {
    u8 pad_0x0[0x544];
    f32 scale_x;  // 0x544
    f32 scale_y;  // 0x548
    u8 pad_0x54c[0x4];
    f32 max_x;  // 0x550
    f32 max_y;  // 0x554
};

struct UnkBellyMineLaunch_l57e5cc {
    UnkBellyMineOwner_l57e5cc* owner;    // 0x0
    UnkBellyMineTuning_l57e5cc* tuning;  // 0x8
    u8 pad_0x10[0x28];
    CVector3D push;  // 0x38
    bool push_set;   // 0x44
    u8 pad_0x45[0xf];
    bool launched;  // 0x54
    u8 pad_0x55[0x3];
    CVector2D dir;  // 0x58
};

struct UnkBellyMineAI_l57e5cc {
    u8 pad_0x0[0x146c8];
    UnkBellyMineLaunch_l57e5cc launch;  // 0x146c8
};

struct UnkBellyMineHit_l57e5cc {
    u8 pad_0x0[0x14];
    CVector3D pos;     // 0x14
    CVector3D normal;  // 0x20
};

void fn_710057e5cc(UnkBellyMineAI_l57e5cc* self, const UnkBellyMineHit_l57e5cc* hit) {
    UnkBellyMineLaunch_l57e5cc& launch = self->launch;
    launch.launched = true;
    CVector2D dir;
    fn_710007b430(&dir, &hit->pos);
    launch.dir.x = dir.x;
    launch.dir.y = dir.y;

    const CVector3D& velocity = launch.owner->velocity;
    launch.push.x = velocity.x;
    launch.push.y = velocity.y;
    launch.push.z = velocity.z;
    f32 z = launch.push.z;
    f32 abs_x = fabsf(launch.push.x);
    UnkBellyMineTuning_l57e5cc* tuning = launch.tuning;
    f32 limit_x = abs_x > tuning->max_x ? tuning->max_x : abs_x;
    f32 abs_y = fabsf(launch.push.y);
    f32 limit_y = abs_y > tuning->max_y ? tuning->max_y : abs_y;

    CVector3D normal = hit->normal;
    normal = base::math::Normalized(normal);
    CVector3D heading = launch.push;
    heading = base::math::Normalized(heading);
    f32 side = base::math::Dot(CVector3D{-normal.y, normal.x, 0.0f}, heading);
    launch.push = CVector3D{side - normal.x, side - normal.y, side - normal.z};

    launch.push.x = launch.push.x * (limit_x * fabsf(launch.tuning->scale_x));
    launch.push.y = launch.push.y * (limit_y * fabsf(launch.tuning->scale_y));
    launch.push.z = z;
    launch.push_set = true;
    fn_710057ec5c(reinterpret_cast<UnkBellyMineAI_A3_b64*>(self), 0x94c9351292223983ULL);
}
