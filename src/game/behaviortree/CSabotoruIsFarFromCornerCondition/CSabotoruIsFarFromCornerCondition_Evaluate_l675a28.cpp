// behaviortree::CSabotoruIsFarFromCornerCondition's unit (unit 997): fn_7100675a28 is true when the
// Sabotoru's path from its corner (its home or spawn point) is longer than a radius plus its reach.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkVec2f_A5.h"
#include "game/behaviortree/UnkSabotoruSearchOut_l675d54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkPolygon2D_710011958c;

// The Sabotoru's corner tunables (at +0x146dc of its AI).
struct UnkSabotoruCorner_l675a28 {
    f32 radius_near;  // 0x0
    f32 radius_far;   // 0x4
    u8 pad_0x8[0x14];
    Vector3 corner;  // 0x1c
    Vector3 home;    // 0x28
};

struct UnkSabotoruAI_l675a28 : ReflectedObject {
    u8 pad_0x8[0x60];
    u8 follower[0x30];  // 0x68, the path follower
    u8 pad_0x98[0x146dc - 0x98];
    UnkSabotoruCorner_l675a28 corner;  // 0x146dc
};

// What the movement's states share.
struct UnkSabotoruState_l675a28 {
    void* vtable;
};

// The state the movement holds when its kind is 1: the one that follows a path.
struct UnkSabotoruPathState_l675a28 : UnkSabotoruState_l675a28 {
    u8 pad_0x8[0x81];
    u8 flag;  // 0x89
    u8 pad_0x8a[2];
    CVector2D pos;  // 0x8c
    u8 pad_0x94[8];
    u32 edge;  // 0x9c
};

struct UnkSabotoruMovement_l675a28 : ReflectedObject {
    u8 pad_0x8[0x50];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x8e8 - 0x64];
    UnkSabotoruState_l675a28 state;  // 0x8e8
    u8 pad_0x8f0[0x9e4 - 0x8f0];
    CVector2D facing;  // 0x9e4
    u8 pad_0x9ec[0xa0c - 0x9ec];
    u8 reversed;  // 0xa0c
};

struct UnkSabotoruSpawnHolder_l675a28 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkSabotoruOwner_l675a28 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    UnkSabotoruMovement_l675a28* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    UnkSabotoruAI_l675a28* ai;  // 0x240
    u8 pad_0x248[0x37c - 0x248];
    f32 reach;  // 0x37c
    u8 pad_0x380[0x18];
    UnkSabotoruSpawnHolder_l675a28* spawn;  // 0x398
};

struct UnkFarFromCornerCondition_l675a28 {
    u8 pad_0x0[0x18];
    UnkSabotoruOwner_l675a28* owner;  // 0x18
};

struct UnkSabotoruSelf_l675d54;
bool fn_7100675d54(UnkSabotoruSelf_l675d54* self, const CVector3D* corner);
void fn_710011958c(UnkPolygon2D_710011958c* polygon, u32 vertex, const CVector2D* point, bool flag, f32 a,
                   void* c, void* d, void* e, void* f, f32 b, void* g, void* h);

// Whether `value` is within `tolerance` of `center`.
static inline bool IsNear(f32 value, f32 center, f32 tolerance) {
    return center - tolerance <= value && center + tolerance >= value;
}

// Component-wise copies, as the game's vectors copy.
static inline void Assign(CVector2D* out, const CVector2D& v) {
    out->x = v.x;
    out->y = v.y;
}

static inline const CVector3D* AsVector3D(const Vector3& v) {
    return reinterpret_cast<const CVector3D*>(&v);
}

// The third column of a transform: the direction it faces.
static inline CVector3D UnkAxisZ(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

bool fn_7100675a28(UnkFarFromCornerCondition_l675a28* self) {
    if (!self->owner)
        return false;
    UnkSabotoruAI_l675a28* ai = self->owner->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100677dd4()))
        return false;
    UnkSabotoruMovement_l675a28* movement = self->owner->movement;
    if (!movement || !fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()))
        return false;

    const UnkSabotoruCorner_l675a28* tunable = &ai->corner;
    u32 kind = fn_71010cc3a4(movement);
    UnkSabotoruPathState_l675a28* state = static_cast<UnkSabotoruPathState_l675a28*>(&movement->state);
    if (kind != 1)
        return false;

    const u32 edge = state->edge;
    CVector2D from;
    Assign(&from, state->pos);
    Vector3 corner = tunable->corner;
    {
        CVector2D at;
        fn_710007b430(&at, AsVector3D(corner));
        if (IsNear(state->pos.x, at.x, 1.0f) && IsNear(state->pos.y, at.y, 1.0f))
            return false;
    }

    UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(ai->follower);
    UnkSabotoruSpawnHolder_l675a28* spawn = self->owner->spawn;
    ReflectedObject* point = spawn ? spawn->component : nullptr;
    if (!point || !fn_710009d50c(point->refl_GetDynamicClass(), fn_7100a1b7b4())) {
        const Vector3 home = tunable->home;
        corner = home;
    }

    f32 radius = tunable->radius_near;
    const Vector3 query = corner;
    if (!fn_7100675d54(reinterpret_cast<UnkSabotoruSelf_l675d54*>(self), AsVector3D(query)))
        radius = tunable->radius_far;
    f32 remaining = radius + self->owner->reach;
    CVector2D facing;
    Assign(&facing, movement->facing);

    UnkVec2f_A5 nearest(0.0f, 0.0f);
    u32 forward;
    bool blocked;
    s32 edge_from = -1;
    s32 edge_to = -1;
    f32 distance = -1.0f;
    UnkSabotoruSearchOut_l675d54 out;
    const bool flag = (movement->reversed != 0) != (state->flag != 0);

    CVector2D to;
    fn_710007b430(&to, AsVector3D(corner));
    CVector2D dir;
    fn_710007b430(&dir, &movement->dir);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    CVector2D ahead;
    CVector3D axis = UnkAxisZ(m);
    fn_710007b430(&ahead, &axis);

    fn_710035e8d8(follower, &state->pos, &to, &dir, &ahead, flag, reinterpret_cast<CVector2D*>(&nearest), &forward,
                  0.0f, &blocked, reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                  reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&out),
                  std::function<void()>());

    fn_710011958c(reinterpret_cast<UnkPolygon2D_710011958c*>(follower), edge, &from,
                  reinterpret_cast<const bool&>(forward), remaining, &corner, nullptr, nullptr, nullptr, -1.0f,
                  &remaining, &facing);
    return remaining <= 0.0f;
}
