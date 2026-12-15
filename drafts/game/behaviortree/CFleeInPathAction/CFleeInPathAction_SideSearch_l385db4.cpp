// CFleeInPathAction's unit: runs the path follower's side search (fn_710035e8d8) from the actor's position
// and returns the point it finds in `point`. Names and layouts are placeholders.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAIPathFollower;

struct UnkFleeState_l385db4 {
    u8 pad_0x0[0x89];
    u8 flag_a;  // 0x89
    u8 pad_0x8a[0x124 - 0x8a];
    u8 flag_b;  // 0x124
};

struct UnkFleeMovement_l385db4 {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x8e8 - 0x64];
    UnkFleeState_l385db4 state;  // 0x8e8
};

struct UnkFleeOwner_l385db4 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    UnkFleeMovement_l385db4* movement;  // 0x218
};

struct UnkFleeAction_l385db4 {
    u8 pad_0x0[0x18];
    UnkFleeOwner_l385db4* owner;  // 0x18
    u8 pad_0x20[0x40 - 0x20];
    u8* follower_base;  // 0x40
};

static inline CVector3D UnkTranslation(const void* actor) {
    const f32* f = static_cast<const f32*>(actor);
    CVector3D v;
    v.x = f[0x44 / 4];
    v.y = f[0x54 / 4];
    v.z = f[0x64 / 4];
    return v;
}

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
    UnkFleeState_l385db4* state = kind == 1 ? &movement->state : nullptr;
    if (!((kind == 1) & (self->follower_base != nullptr)))
        return;

    UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(self->follower_base + 0x68);
    bool flag = (state->flag_b != 0) ^ (state->flag_a != 0);
    bool blocked;
    u32 out_0x7;
    s32 edge_from = -1;
    s32 edge_to = -1;
    f32 distance = -1.0f;
    UnkAIPathSearchOut out;
    CVector2D from;
    CVector2D to;
    CVector2D dir;
    CVector2D facing;
    {
        CVector3D pos = UnkTranslation(self->owner);
        fn_710007b430(&from, &pos);
    }
    fn_710007b430(&to, target);
    fn_710007b430(&dir, &movement->dir);
    {
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        CVector3D axis = UnkAxisZ(m);
        fn_710007b430(&facing, &axis);
    }

    fn_710035e8d8(follower, &from, &to, &dir, &facing, flag, point, &out_0x7, 0.0f, &blocked,
                  reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                  reinterpret_cast<u32*>(&distance), &out, std::function<void()>());
}
