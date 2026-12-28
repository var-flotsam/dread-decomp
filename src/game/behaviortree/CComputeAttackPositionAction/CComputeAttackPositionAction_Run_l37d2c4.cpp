// CComputeAttackPositionAction's unit: when the actor's AI wants an attack position and the movement is in
// mode 1, runs a path side search from the actor toward its target and publishes the point found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkAttackAI_l37d2c4 {
    u8 pad_0x0[0x3f];
    bool wants_position;  // 0x3f
    u8 pad_0x40[0x28];
    u8 follower[0x30];  // 0x68, the path follower
};

struct UnkAttackMovement_l37d2c4 {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x971 - 0x64];
    u8 field_0x971;
    u8 pad_0x972[0xa0c - 0x972];
    u8 field_0xa0c;
};

struct UnkAttackOwner_l37d2c4 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    UnkAttackAI_l37d2c4* ai;  // 0x240
};

static inline CVector3D UnkTranslation(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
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

// The side search's result as this function holds it: 0x14 bytes.
struct UnkAttackSearchOut_l37d2c4 {
    CVector2D a;
    CVector2D b;
    f32 distance;

    UnkAttackSearchOut_l37d2c4() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};

struct UnkComputeAttackPosition_l37d2c4 {
    u8 pad_0x0[0x18];
    UnkAttackOwner_l37d2c4* owner;  // 0x18
    u8 pad_0x20[0xc];
    bool found;  // 0x2c
    u8 pad_0x2d[3];
    CVector3D position;  // 0x30
    u8 pad_0x3c[0xc];
    bool clockwise;  // 0x48
    u8 pad_0x49[7];
    StringPoolEntry* position_record;  // 0x50
    StringPoolEntry* sClockwise;       // 0x58
};

u32 fn_710037d2c4(UnkComputeAttackPosition_l37d2c4* self) {
    self->found = false;
    if (self->owner->ai) {
        self->found = self->owner->ai->wants_position;
        ReflectedObject* mv = self->owner->movement;
        ReflectedObject* movement_obj = mv && fn_710009d50c(mv->refl_GetDynamicClass(), fn_71010c74e0()) ? mv : nullptr;
        UnkAttackMovement_l37d2c4* movement = reinterpret_cast<UnkAttackMovement_l37d2c4*>(movement_obj);
        if (fn_71010cc3a4(movement) == 1) {
            bool flip = (movement->field_0xa0c != 0) ^ (movement->field_0x971 != 0);
            UnkAttackOwner_l37d2c4* owner = self->owner;
            UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(owner->ai->follower);
            CVector2D point;
            point.x = 0.0f;
            point.y = 0.0f;
            u32 forward;
            bool blocked;
            s32 edge_from = -1;
            s32 edge_to = -1;
            f32 distance = -1.0f;
            UnkAttackSearchOut_l37d2c4 out;

            CVector2D from;
            CVector3D from_pos = UnkTranslation(reinterpret_cast<UnkActor*>(owner));
            fn_710007b430(&from, &from_pos);
            UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
            CVector2D to;
            CVector3D target_pos = UnkTranslation(target);
            fn_710007b430(&to, &target_pos);
            CVector2D dir;
            fn_710007b430(&dir, &movement->dir);
            const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
            CVector2D facing;
            CVector3D axis = UnkAxisZ(m);
            fn_710007b430(&facing, &axis);

            fn_710035e8d8(follower, &from, &to, &dir, &facing, flip, &point, &forward, 0.0f, &blocked,
                          reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                          reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&out),
                          std::function<void()>());
            self->position.x = point.x;
            self->position.y = point.y;
            self->position.z = 0.0f;
        }
    }
    if (self->found) {
        if (self->sClockwise != &g_string_pool->empty)
            fn_7100395474(reinterpret_cast<UnkSelf*>(self), &self->sClockwise, self->clockwise);
        if (self->position_record != &g_string_pool->empty)
            fn_7100395600(reinterpret_cast<UnkSelf*>(self), &self->position_record, &self->position);
        return 5;
    }
    return 6;
}
