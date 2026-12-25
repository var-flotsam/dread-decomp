// CRedenkiSwarmControllerComponent's unit: one movement step of a swarm member. Turns its heading (0 to 255
// around the circle) towards its direction by at most the turn rate, speeds it up within 1.1 times the
// controller's speed, moves it along its old heading, and restarts it once its time runs out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/StartColorFadeFromToOverTime.h"
#include "game/UnkTU1159.h"
#include "game/UnkVec3Result.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"
#include "game/CRedenkiSwarmControllerComponent.h"

struct UnkTarget;
struct UnkRedenkiController_b55;

__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_710164a3fc;
extern f32 g_unk_7101a5aed4;  // the turn rate

struct UnkSwarmMember_l65a514 {
    u8 pad_0x0[0x38];
    f32 direction[3];  // 0x38
    u8 pad_0x44[0x118];
    f32 time;          // 0x15c
    f32 speed;         // 0x160
    f32 acceleration;  // 0x164
    f32 heading;       // 0x168
    f32 jerk;          // 0x16c
};
static_assert(__builtin_offsetof(UnkSwarmMember_l65a514, jerk) == 0x16c, "member layout");

struct UnkSwarmController_l65a514;

struct UnkSwarmControllerVtable_l65a514 {
    void* pad_0x0[0x208 / 8];
    f32 (*GetSpeed)(UnkSwarmController_l65a514* self);  // 0x208
};

struct UnkSwarmController_l65a514 {
    UnkSwarmControllerVtable_l65a514* vtable;
};

static inline f32 SafeAcos_l65a514(f32 c) {
    if (c >= 1.0f)
        return 0.0f;
    if (c <= -1.0f)
        return 3.1415927f;
    return acosf(c);
}

// s times v, the scalar first as the original multiplies it.
static inline base::math::CVector3D Scaled_l65a514(f32 s, const base::math::Vector3& v) {
    return base::math::CVector3D{s * v.x, s * v.y, s * v.z};
}

// The offset moved to start at the center, which is read by reference.
inline base::math::CVector3D Moved_l65a514(const base::math::CVector3D& offset, const UnkVec3Result& center) {
    return base::math::CVector3D{offset.x + center.x, offset.y + center.y, offset.z + center.z};
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710065a514(UnkSwarmController_l65a514* self, UnkSwarmMember_l65a514* member, f32 dt) {
    f32 heading = member->heading;
    base::math::Vector3 forward = RotateVec3AboutZ(g_unk_710164a3fc, heading * 6.2831855f / 256.0f);

    f32 x = member->direction[0];
    f32 y = member->direction[1];
    f32 z = member->direction[2];
    base::math::Vector3 right(1.0f, 0.0f, 0.0f);
    f32 dot = x * -right.x + y * -right.y + z * -right.z;
    f32 angle = SafeAcos_l65a514(dot / sqrtf(x * x + y * y + z * z));
    if (y > 0.0f)
        angle = 6.2831855f - angle;
    f32 target = angle * 256.0f / 6.2831855f;

    f32 diff = target - heading;
    f32 maxTurn = fabsf(g_unk_7101a5aed4 * dt);
    if (diff > 128.0f)
        diff -= 256.0f;
    else if (diff < -128.0f)
        diff += 256.0f;
    if (!(fabsf(diff) < maxTurn)) {
        int sign = (diff > 0.0f) - (diff < 0.0f);
        target = heading + maxTurn * (f32)sign;
        if (target < 0.0f)
            target += 256.0f;
        if (target > 256.0f)
            target -= 256.0f;
    }
    fn_71007456fc(reinterpret_cast<UnkUnit2560Element*>(member), target);
    f32 speed = member->speed;
    f32 gain = member->jerk * dt;
    f32 acceleration = member->acceleration + gain;
    member->heading = target;
    member->acceleration = acceleration;

    speed += acceleration * dt;
    f32 time = member->time;
    f32 maxSpeed = self->vtable->GetSpeed(self) * 1.1f;
    if (speed > maxSpeed)
        speed = maxSpeed;
    else if (speed < -maxSpeed)
        speed = -maxSpeed;
    member->speed = speed;

    f32 step = speed * dt;
    base::math::CVector3D pos;
    const UnkVec3Result current = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
    pos = Moved_l65a514(Scaled_l65a514(step, forward), current);
    fn_710074566c(reinterpret_cast<UnkUnit2560Element*>(member), &pos.x);

    if (time <= 0.0f)
        fn_7100655280(reinterpret_cast<UnkRedenkiController_b55*>(self), reinterpret_cast<UnkTarget*>(member));
}
