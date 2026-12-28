// CFleeInPathAction's unit: runs the path follower's side search (fn_710035e8d8) from the actor's position
// toward a target and writes the point of the path it finds to `point`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAIPathFollower;

// The movement's path state (at +0x8e8 of the movement, kind 1).
struct UnkFleePathState_l385db4 {
    u8 pad_0x0[0x89];
    u8 flag_0x89;  // 0x89
    u8 pad_0x8a[0x124 - 0x8a];
    u8 flag_0x124;  // 0x124
};

struct UnkFleeMovement_l385db4 {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x8e8 - 0x64];
    UnkFleePathState_l385db4 state;  // 0x8e8
};

struct UnkFleeOwner_l385db4 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    UnkFleeMovement_l385db4* movement;  // 0x218
};

struct UnkFleeAI_l385db4 {
    u8 pad_0x0[0x68];
    u8 follower[0x30];  // 0x68, the path follower
};

// The side search's result as this function holds it: 0x14 bytes.
struct UnkFleeSearchOut_l385db4 {
    CVector2D a;
    CVector2D b;
    f32 distance;

    UnkFleeSearchOut_l385db4() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};

struct UnkFleeAction_l385db4 {
    u8 pad_0x0[0x18];
    UnkFleeOwner_l385db4* owner;  // 0x18
    u8 pad_0x20[0x40 - 0x20];
    UnkFleeAI_l385db4* ai;  // 0x40
};

static inline CVector3D UnkTranslation(const UnkFleeOwner_l385db4* actor) {
    CVector3D v;
    v.x = actor->transform.m[3];
    v.y = actor->transform.m[7];
    v.z = actor->transform.m[11];
    return v;
}

// The third column of a transform: the direction it faces.
static inline CVector3D UnkAxisZ(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

void fn_7100385db4(UnkFleeAction_l385db4* self, CVector2D* point, const CVector3D* target) {
    UnkFleeMovement_l385db4* movement = self->owner->movement;
    if (!movement)
        return;
    u32 kind = fn_71010cc3a4(movement);
    UnkFleePathState_l385db4* state = kind == 1 ? &movement->state : nullptr;
    if (!((kind == 1) & (self->ai != nullptr)))
        return;

    bool flag = (state->flag_0x124 != 0) ^ (state->flag_0x89 != 0);
    UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(self->ai->follower);
    bool blocked;
    u32 forward;
    s32 edge_from = -1;
    s32 edge_to = -1;
    f32 distance = -1.0f;
    UnkFleeSearchOut_l385db4 out;

    CVector2D from;
    CVector3D pos = UnkTranslation(self->owner);
    fn_710007b430(&from, &pos);
    CVector2D to;
    fn_710007b430(&to, target);
    CVector2D dir;
    fn_710007b430(&dir, &movement->dir);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    CVector2D facing;
    CVector3D axis = UnkAxisZ(m);
    fn_710007b430(&facing, &axis);

    fn_710035e8d8(follower, &from, &to, &dir, &facing, flag, point, &forward, 0.0f, &blocked,
                  reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                  reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&out), std::function<void()>());
}
