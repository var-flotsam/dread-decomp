// CFlockingSwarmControllerComponent unit (unit 1158 of tools/tu_map.py): steers one swarm member's velocity
// towards its desired velocity, turning by at most a tunable rate per second, scales it to the swarm's
// speed and moves the member by it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/GetPositionPlusParentTranslationAndOffset.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU83.h"
#include "game/UnkVec3Result.h"
#include "game/UnkVec3_cs.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkBillboardEntry_be;
struct UnkFlockingSwarm_l742290;
struct UnkSwarmLink_l742290;

void fn_7100742290(UnkFlockingSwarm_l742290* self, UnkSwarmLink_l742290* link, CVector3D* pos);

struct UnkSwarmMember_l741cc8 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x46];
    bool fast;  // 0x6b
    bool slow;  // 0x6c
    u8 pad_0x6d[3];
    Vector3 velocity;  // 0x70
    u8 pad_0x7c[0xc];
    CVector3D forward;  // 0x88
    u8 pad_0x94[0xb4];
};
static_assert(sizeof(UnkSwarmMember_l741cc8) == 0x148, "member size");

struct UnkSwarm_l741cc8 {
    u8 pad_0x0[0x50];
    UnkSwarmMember_l741cc8* members;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110
};

struct UnkSwarmHolder_l741cc8 {
    u8 pad_0x0[0x10];
    UnkSwarm_l741cc8* swarm;  // 0x10
};

struct UnkSwarmTunables_l741cc8 {
    u8 pad_0x0[0x438];
    f32 turn_rate;  // 0x438
    u8 pad_0x43c[0x14];
    bool check_reverse;  // 0x450
};

struct UnkFlockingSwarm_l741cc8 {
    u8 pad_0x0[0xe8];
    UnkSwarmHolder_l741cc8* holder;  // 0xe8
    u8 pad_0xf0[0xe0];
    bool has_leaders;  // 0x1d0
    u8 pad_0x1d1[3];
    s32 leader;  // 0x1d4
    s32 follower;  // 0x1d8
    u8 pad_0x1dc[0xe0];
    f32 speed;  // 0x2bc
    u8 pad_0x2c0[0x68];
    UnkSwarmTunables_l741cc8* tunables;  // 0x328
    u8 pad_0x330[4];
    f32 field_0x334;
    u8 pad_0x338[0x30];
    u8 desired[0x28];  // 0x368
    u8 pad_0x390[4];
    bool constrained;  // 0x394
};

// Whether v is outside [-0.001, 0.001] (or not a number).
static inline bool NotNearZero_l741cc8(f32 v) {
    return !(v + 0.001f >= 0.0f) || !(v - 0.001f <= 0.0f);
}

// Scales v to length one in place; a zero vector stays zero.
template <class V>
inline void NormalizeInPlace_l741cc8(V& v) {
    const f32 scale = InvLengthEps(v);
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}

void fn_7100741cc8(UnkFlockingSwarm_l741cc8* self, s32 index, f32 dt) {
    // As the unit's other functions read it: a null holder is taken as the swarm itself.
    UnkSwarm_l741cc8* swarm = reinterpret_cast<UnkSwarm_l741cc8*>(self->holder);
    if (swarm)
        swarm = self->holder->swarm;
    UnkSwarmMember_l741cc8* member =
        index < swarm->count && swarm->members ? &swarm->members[index] : nullptr;
    if (member == nullptr || !member->active)
        return;

    const CVector3D desired = *reinterpret_cast<const CVector3D*>(fn_71000cc374(self->desired, index));
    Vector3 vel = member->velocity;
    const CVector3D diff = {desired.x - vel.x, desired.y - vel.y, desired.z - vel.z};
    if (NotNearZero_l741cc8(diff.x) || NotNearZero_l741cc8(diff.y) || NotNearZero_l741cc8(diff.z)) {
        f32 max_turn = self->tunables->turn_rate;
        CVector3D forward = member->forward;
        NormalizeInPlace_l741cc8(forward);
        max_turn *= dt;
        if (self->tunables->check_reverse) {
            f32 cos_forward = (forward.x * vel.x + forward.y * vel.y + forward.z * vel.z) / Length(vel);
            if (cos_forward < -0.5f) {
                max_turn *= 9.0f;
                self->field_0x334 = 0.1f;
            }
        }

        f32 dot = diff.x * vel.x + diff.y * vel.y + diff.z * vel.z;
        f32 cos_angle = dot / (Length(diff) * Length(vel));
        f32 angle;
        if (cos_angle >= 1.0f)
            angle = 0.0f;
        else if (cos_angle <= -1.0f)
            angle = 3.14159265f;
        else
            angle = acosf(cos_angle);

        const CVector3D step = Normalized(diff) * 10.0f * dt;
        vel = Vector3(vel.x + step.x, vel.y + step.y, vel.z + step.z);
        if (!(angle < max_turn)) {
            // Turn the other way when the difference lies on the right of the velocity (about z).
            const Vector3 right = Cross(vel, Vector3(0.0f, 0.0f, 1.0f));
            if (diff.x * right.x + diff.y * right.y + diff.z * right.z > 0.0f)
                vel = RotateVec3AboutZ(vel, -max_turn);
            else
                vel = RotateVec3AboutZ(vel, max_turn);
        }

        f32 speed = self->speed;
        if (member->fast)
            speed *= 1.2f;
        else if (member->slow)
            speed *= 0.9f;
        if (self->has_leaders) {
            if (self->leader == index)
                speed *= 1.2f;
            else if (self->follower == index)
                speed *= 0.8f;
        }

        NormalizeInPlace_l741cc8(vel);
        vel.x *= speed;
        vel.y *= speed;
        vel.z *= speed;
        member->velocity = vel;
    }

    UnkVec3Result pos = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
    pos.x = vel.x * dt + pos.x;
    pos.y = vel.y * dt + pos.y;
    pos.z = 0.0f;
    CVector3D* target = reinterpret_cast<CVector3D*>(&pos);
    if (self->constrained)
        fn_7100742290(reinterpret_cast<UnkFlockingSwarm_l742290*>(self),
                      reinterpret_cast<UnkSwarmLink_l742290*>(member), target);
    fn_7100745e74(reinterpret_cast<UnkBillboardEntry_be*>(member), target, false);
}
