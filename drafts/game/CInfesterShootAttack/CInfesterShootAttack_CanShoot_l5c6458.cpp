// CInfesterShootAttack's unit (tools/tu_map.py, unit 887): which way the infester shoots. Off a wall it tells
// whether the target is in front; on one it runs the AI's side search toward the target and compares where it ends
// with the ends of the AI's path. Inferred names, layouts and comments are unchecked unless marked.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// The movement's path state (at +0x8e8 of the movement, kind 1).
struct UnkInfesterShootPathState_l5c6458 {
    u8 pad_0x0[0x89];
    bool flag;      // 0x89
    u8 pad_0x8a[2];
    CVector2D pos;  // 0x8c
};

struct UnkInfesterShootMovement_l5c6458 {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x8e8 - 0x64];
    UnkInfesterShootPathState_l5c6458 state;  // 0x8e8
};

struct UnkInfesterShootAI_l5c6458 {
    u8 pad_0x0[0x68];
    u8 follower[0x30];  // 0x68, the path follower
};

struct UnkInfesterShootOwner_l5c6458 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    ReflectedObject* ai;  // 0x240
};

// What the side search fills, as this function lays it out: 0x14 bytes, aligned to 4 (game/UnkAIPathSearch.h).
struct UnkInfesterShootSearch_l5c6458 {
    CVector2D a;
    CVector2D b;
    f32 distance;

    UnkInfesterShootSearch_l5c6458() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};

struct UnkInfesterShoot_A3_b73 {
    u8 pad_0x0[0x8];
    UnkInfesterShootOwner_l5c6458* owner;  // 0x8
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

// A 3D point or direction seen in the plane the infester moves in.
struct UnkPlanar_l5c6458 : CVector2D {
    explicit UnkPlanar_l5c6458(const CVector3D& v) { fn_710007b430(this, &v); }

    const CVector2D* Get() const { return this; }
};

inline bool IsWithin_l5c6458(f32 value, f32 target, f32 tolerance) {
    return target - tolerance <= value && target + tolerance >= value;
}

inline bool IsNear_l5c6458(const CVector2D& p, const CVector2D& target, f32 tolerance) {
    return IsWithin_l5c6458(p.x, target.x, tolerance) && IsWithin_l5c6458(p.y, target.y, tolerance);
}

bool fn_71005c6458(UnkInfesterShoot_A3_b73* self) {
    if (!IsWithin_l5c6458(0.0f, fn_710002614c(&self->owner->transform).m[5], 0.3f)) {
        // Whether the target lies in front.
        const CVector3D facing = UnkAxisZ(fn_710002614c(&self->owner->transform));
        UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
        const CVector3D to_target = base::math::Normalized(
            UnkTranslation(target) - UnkTranslation(reinterpret_cast<UnkActor*>(self->owner)));
        return base::math::Dot(facing, to_target) > 0.0f;
    }

    // On a wall: whether the shot goes forward along the AI's path.
    s32 disagree = 0;
    bool side;
    {
        CVector3D start;
        start.x = 0.0f;
        start.y = 0.0f;
        start.z = 0.0f;
        CVector3D end;
        end.x = 0.0f;
        end.y = 0.0f;
        end.z = 0.0f;

        ReflectedObject* mv = self->owner->movement;
        ReflectedObject* movement_obj =
            mv && fn_710009d50c(mv->refl_GetDynamicClass(), fn_71010c74e0()) ? mv : nullptr;
        UnkInfesterShootMovement_l5c6458* movement = reinterpret_cast<UnkInfesterShootMovement_l5c6458*>(movement_obj);
        UnkInfesterShootPathState_l5c6458* state = fn_71010cc3a4(movement) == 1 ? &movement->state : nullptr;

        ReflectedObject* o = self->owner->ai;
        ReflectedObject* ai_obj = o && fn_710009d50c(o->refl_GetDynamicClass(), fn_71005ca678()) ? o : nullptr;
        UnkInfesterShootAI_l5c6458* ai = reinterpret_cast<UnkInfesterShootAI_l5c6458*>(ai_obj);
        UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(ai->follower);

        bool found;
        {
            u32 kind = 2;
            found = fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(ai),
                                  reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                                  reinterpret_cast<UnkBigFistLimit_ovb0050*>(&start),
                                  reinterpret_cast<UnkBigFistLimit_ovb0050*>(&end));
        }
        if (!found)
            return false;

            const bool forward = state->flag;
            CVector2D point = {0.0f, 0.0f};
            bool reached;
            bool blocked;
            s32 edge_from = -1;
            s32 edge_to = -1;
            f32 distance = -1.0f;
            UnkInfesterShootSearch_l5c6458 out;
            fn_710035e8d8(
                follower, UnkPlanar_l5c6458(UnkTranslation(reinterpret_cast<UnkActor*>(self->owner))).Get(),
                UnkPlanar_l5c6458(UnkTranslation(fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner)))).Get(),
                UnkPlanar_l5c6458(movement->dir).Get(),
                UnkPlanar_l5c6458(UnkAxisZ(fn_710002614c(&self->owner->transform))).Get(), forward, &point,
                reinterpret_cast<u32*>(&reached), 0.0f, &blocked, reinterpret_cast<f32*>(&edge_from),
                reinterpret_cast<f32*>(&edge_to), reinterpret_cast<u32*>(&distance),
                reinterpret_cast<UnkAIPathSearchOut*>(&out), std::function<void()>());

            // The path's two ends decide when the search and the movement are both at one; otherwise the search must
            // agree with the way the movement goes.
            if (IsNear_l5c6458(UnkPlanar_l5c6458(end), point, 1.0f) &&
                IsNear_l5c6458(UnkPlanar_l5c6458(end), state->pos, 1.0f)) {
                side = forward;
            } else if (IsNear_l5c6458(UnkPlanar_l5c6458(start), point, 1.0f) &&
                       IsNear_l5c6458(UnkPlanar_l5c6458(start), state->pos, 1.0f)) {
                side = !forward;
            } else if (reached && forward) {
                side = true;
            } else {
                disagree = reached || forward;
                side = true;
            }
    }
    if (disagree)
        return false;
    return side;
}
