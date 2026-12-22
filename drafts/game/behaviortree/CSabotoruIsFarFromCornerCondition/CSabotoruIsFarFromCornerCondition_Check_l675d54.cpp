// behaviortree::CSabotoruIsFarFromCornerCondition unit: runs the AI path follower's side search from
// the movement's corner toward a position and checks the side it reports. Names and layouts are placeholders.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// The movement's path state (at +0x8e8 of the movement, kind 1).
struct UnkSabotoruPathState_l675d54 {
    u8 pad_0x0[0x89];
    u8 flag;  // 0x89
    u8 pad_0x8a[2];
    CVector2D pos;  // 0x8c
};

struct UnkSabotoruMovement_l675d54 {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x8e8 - 0x64];
    UnkSabotoruPathState_l675d54 state;  // 0x8e8
    u8 pad_0x97c[0xa0c - 0x97c];
    u8 reversed;  // 0xa0c
};

struct UnkSabotoruAI_l675d54 {
    u8 pad_0x0[0x68];
    u8 follower[0x30];  // 0x68, the path follower
};

struct UnkSabotoruOwner_l675d54 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    UnkSabotoruAI_l675d54* ai;  // 0x240
};

// The search result as this caller lays it out: 0x14 bytes, four-byte aligned.
struct UnkSabotoruSearchOut_l675d54 {
    u32 a[2];
    u32 b[2];
    f32 distance;

    UnkSabotoruSearchOut_l675d54() : a{0, 0}, b{0, 0}, distance(-1.0f) {}
};

struct UnkSabotoruSelf_l675d54 {
    u8 pad_0x0[0x18];
    UnkSabotoruOwner_l675d54* owner;  // 0x18
};

// The third column of a transform: the direction it faces.
static inline CVector3D UnkAxisZ(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

bool fn_7100675d54(UnkSabotoruSelf_l675d54* self, const CVector3D* pos) {
    ReflectedObject* obj = self->owner->movement;
    if (obj && fn_710009d50c(obj->refl_GetDynamicClass(), fn_71010c74e0()) && fn_71010cc3a4(obj) == 1) {
        UnkSabotoruMovement_l675d54* movement = reinterpret_cast<UnkSabotoruMovement_l675d54*>(obj);
        UnkSabotoruPathState_l675d54* state = &movement->state;
        bool flag = (movement->reversed != 0) ^ (state->flag != 0);
        UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(self->owner->ai->follower);
        CVector2D point = {0.0f, 0.0f};
        bool forward;
        bool blocked;
        s32 edge_from = -1;
        s32 edge_to = -1;
        f32 distance = -1.0f;
        const CVector2D* from = &state->pos;
        UnkSabotoruSearchOut_l675d54 out;

        CVector2D to;
        fn_710007b430(&to, pos);
        CVector2D dir;
        fn_710007b430(&dir, &movement->dir);
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        CVector2D facing;
        CVector3D axis = UnkAxisZ(m);
        fn_710007b430(&facing, &axis);

        fn_710035e8d8(follower, from, &to, &dir, &facing, flag, &point, reinterpret_cast<u32*>(&forward), 0.0f,
                      &blocked, reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                      reinterpret_cast<u32*>(&distance),
                      reinterpret_cast<UnkAIPathSearchOut*>(&out), std::function<void()>());
        if (flag == !forward)
            return false;
    }
    return true;
}
