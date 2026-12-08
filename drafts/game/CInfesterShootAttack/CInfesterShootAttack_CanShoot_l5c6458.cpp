// CInfesterShootAttack's unit (tools/tu_map.py, unit 887): fn_71005c6458 tells whether the infester may
// shoot: off level it checks the target is in front, on level it runs the AI's side search and compares
// where it ends with the AI's limits. Names and layouts are placeholders.
#include <functional>

#include "base/math/CVector.h"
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
using base::reflection::CType;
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

struct UnkInfesterShootSelf_l5c6458 {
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

static inline bool IsNear(f32 value, f32 target, f32 tolerance) {
    return value + tolerance >= target && value - tolerance <= target;
}

// Whether a 2D point lies within one unit of a 3D point seen from above.
static inline bool IsAt(const CVector2D& p, const CVector3D& v) {
    CVector2D q;
    fn_710007b430(&q, &v);
    return IsNear(p.x, q.x, 1.0f) && IsNear(p.y, q.y, 1.0f);
}

// On level ground: run the side search toward the target and see which of the AI's limits it ends at.
static inline bool CanShootLevel(UnkInfesterShootSelf_l5c6458* self) {
    CVector3D lo;
    lo.x = 0.0f;
    lo.y = 0.0f;
    lo.z = 0.0f;
    CVector3D hi;
    hi.x = 0.0f;
    hi.y = 0.0f;
    hi.z = 0.0f;

    ReflectedObject* mv = self->owner->movement;
    ReflectedObject* movement_obj = mv && fn_710009d50c(mv->refl_GetDynamicClass(), fn_71010c74e0()) ? mv : nullptr;
    UnkInfesterShootMovement_l5c6458* movement = reinterpret_cast<UnkInfesterShootMovement_l5c6458*>(movement_obj);
    UnkInfesterShootPathState_l5c6458* state = fn_71010cc3a4(movement) == 1 ? &movement->state : nullptr;

    ReflectedObject* o = self->owner->ai;
    ReflectedObject* ai_obj = o && fn_710009d50c(o->refl_GetDynamicClass(), fn_71005ca678()) ? o : nullptr;
    UnkInfesterShootAI_l5c6458* ai = reinterpret_cast<UnkInfesterShootAI_l5c6458*>(ai_obj);

    {
        u32 kind = 2;
        if (!fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(ai), reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                           reinterpret_cast<UnkBigFistLimit_ovb0050*>(&lo),
                           reinterpret_cast<UnkBigFistLimit_ovb0050*>(&hi)))
            return false;
    }

    bool flag = state->flag;
    CVector2D point;
    point.x = 0.0f;
    point.y = 0.0f;
    bool reached;
    bool blocked;
    s32 edge_from = -1;
    s32 edge_to = -1;
    f32 distance = -1.0f;
    UnkAIPathSearchOut out;

    UnkActor* owner = reinterpret_cast<UnkActor*>(self->owner);
    CVector2D from;
    CVector3D owner_pos = UnkTranslation(owner);
    fn_710007b430(&from, &owner_pos);
    UnkActor* target = fn_7100d7c990(owner);
    CVector2D to;
    CVector3D target_pos = UnkTranslation(target);
    fn_710007b430(&to, &target_pos);
    CVector2D dir;
    fn_710007b430(&dir, &movement->dir);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    CVector2D facing;
    CVector3D axis = UnkAxisZ(m);
    fn_710007b430(&facing, &axis);

    fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(ai->follower), &from, &to, &dir, &facing, flag, &point,
                  reinterpret_cast<u32*>(&reached), 0.0f, &blocked, reinterpret_cast<f32*>(&edge_from),
                  reinterpret_cast<f32*>(&edge_to), reinterpret_cast<u32*>(&distance), &out,
                  std::function<void()>());

    if (IsAt(point, hi) && IsAt(state->pos, hi))
        return flag;
    if (IsAt(point, lo) && IsAt(state->pos, lo))
        return !flag;
    if (reached && flag)
        return true;
    return !flag && !reached;
}

bool fn_71005c6458(UnkInfesterShootSelf_l5c6458* self) {
    if (IsNear(fn_710002614c(&self->owner->transform).m[5], 0.0f, 0.3f))
        return CanShootLevel(self);

    // Otherwise: whether the target lies in front.
    CVector3D forward = UnkAxisZ(fn_710002614c(&self->owner->transform));
    UnkActor* owner = reinterpret_cast<UnkActor*>(self->owner);
    UnkActor* target = fn_7100d7c990(owner);
    f32 dx = target->field_0x44 - owner->field_0x44;
    f32 dy = target->field_0x54 - owner->field_0x54;
    f32 dz = target->field_0x64 - owner->field_0x64;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    dx *= inv;
    dy *= inv;
    dz *= inv;
    return forward.x * dx + forward.y * dy + forward.z * dz > 0.0f;
}
