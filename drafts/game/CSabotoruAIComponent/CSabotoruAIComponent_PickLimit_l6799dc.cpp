// CSabotoruAIComponent's unit: fn_71006799dc takes the two limits of kind 2 (fn_71010fc864), runs the
// path follower's side search toward one of them and stores as the target the limit the movement is not
// already at (or, at neither, the one its flags pick). Names and layouts are placeholders.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// A point of the limits fn_71010fc864 reports (zero unless set).
struct UnkBigFistLimit_ovb0050 {
    f32 x, y, z;
    UnkBigFistLimit_ovb0050() : x(0.0f), y(0.0f), z(0.0f) {}
};

// The kind of limits asked for (an 8-byte slot).
struct UnkBigFistKind_ovb0050 {
    u32 value;
    u32 unk_0x4;
};

struct UnkSabotoruRange_l6799dc {
    u8 pad_0x0[0x498];
    f32 margin;  // 0x498
};

struct UnkSabotoruMovement_l6799dc {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x971 - 0x64];
    u8 field_0x971;
    u8 pad_0x972[2];
    CVector2D pos;  // 0x974
    u8 pad_0x97c[0xa0c - 0x97c];
    u8 field_0xa0c;
};

struct UnkSabotoruOwner_l6799dc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    ReflectedObject* movement;  // 0x1f0
};

struct UnkSabotoruAI_l6799dc {
    u8 pad_0x0[0x30];
    UnkSabotoruOwner_l6799dc* owner;  // 0x30
    u8 pad_0x38[0x30];
    u8 follower[8];  // 0x68, the path follower
    u32 field_0x70;
    u8 pad_0x74[0x20];
    u8 field_0x94;
    u8 pad_0x95[0x14704 - 0x95];
    UnkBigFistLimit_ovb0050 target;  // 0x14704
    u8 pad_0x14710[0x60];
    UnkSabotoruRange_l6799dc* range;  // 0x14770
};

static inline CVector3D UnkTranslation(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[3];
    v.y = m.m[7];
    v.z = m.m[11];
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

// Whether the limit lies within the range's margin of the movement's position.
static inline bool UnkIsNear(UnkSabotoruAI_l6799dc* self, UnkSabotoruMovement_l6799dc* movement,
                             const UnkBigFistLimit_ovb0050* limit) {
    CVector2D p;
    fn_710007b430(&p, reinterpret_cast<const CVector3D*>(limit));
    f32 margin = self->range->margin;
    if (movement->pos.x + margin < p.x || movement->pos.x - margin > p.x)
        return false;
    if (movement->pos.y + margin < p.y || movement->pos.y - margin > p.y)
        return false;
    return true;
}

bool fn_71006799dc(UnkSabotoruAI_l6799dc* self) {
    CVector2D point = {0.0f, 0.0f};
    UnkBigFistLimit_ovb0050 first;
    UnkBigFistLimit_ovb0050 second;
    bool found;
    {
        UnkBigFistKind_ovb0050 kind;
        kind.value = 2;
        found = fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(self), &kind, &first, &second);
    }
    if (!found)
        return false;

    ReflectedObject* mv = self->owner->movement;
    ReflectedObject* movement_obj = mv && fn_710009d50c(mv->refl_GetDynamicClass(), fn_71010c74e0()) ? mv : nullptr;
    UnkSabotoruMovement_l6799dc* movement = reinterpret_cast<UnkSabotoruMovement_l6799dc*>(movement_obj);
    if (fn_71010cc3a4(movement) != 1)
        return false;

    bool flip = (movement->field_0xa0c != 0) ^ (movement->field_0x971 != 0);
    if (self->field_0x70 == (self->field_0x70 != 0 && self->field_0x94 == 0))
        return false;

    UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(self->follower);
    u32 forward;
    bool blocked;
    s32 edge_from = -1;
    s32 edge_to = -1;
    f32 distance = -1.0f;
    UnkAIPathSearchOut out;

    CVector2D from;
    CVector3D pos = UnkTranslation(self->owner->transform);
    fn_710007b430(&from, &pos);
    CVector2D to;
    fn_710007b430(&to, reinterpret_cast<const CVector3D*>(&second));
    CVector2D dir;
    fn_710007b430(&dir, &movement->dir);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    CVector2D facing;
    CVector3D axis = UnkAxisZ(m);
    fn_710007b430(&facing, &axis);

    fn_710035e8d8(follower, &from, &to, &dir, &facing, flip, &point, &forward, 0.0f, &blocked,
                  reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                  reinterpret_cast<u32*>(&distance), &out, std::function<void()>());

    const UnkBigFistLimit_ovb0050* pick;
    if (UnkIsNear(self, movement, &second))
        pick = &first;
    else if (UnkIsNear(self, movement, &first))
        pick = &second;
    else
        pick = flip ? &second : &first;
    self->target.x = pick->x;
    self->target.y = pick->y;
    self->target.z = pick->z;
    return true;
}
