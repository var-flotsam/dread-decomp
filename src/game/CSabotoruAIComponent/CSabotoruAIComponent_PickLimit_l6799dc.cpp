// CSabotoruAIComponent's unit: fn_71006799dc takes the two limits of kind 2 (fn_71010fc864), runs the
// path follower's side search toward one of them and stores as the target the limit the movement is not
// already at (or, at neither, the one its flags pick).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkTU2702.h"
#include "game/UnkVec2f_A5.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkAIPathFollower;
struct UnkSabotoruActor_A3_b75;

struct UnkSabotoruAI_A3_b75 {
    u8 pad_0x0[0x30];
    UnkSabotoruActor_A3_b75* actor;
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x14704 - 0x1260 - sizeof(CBlackboard)];
    base::math::CVector3D home;  // 0x14704
};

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

// The movement's path state (at +0x8e8 of the movement, kind 1).
struct UnkSabotoruPathState_l6799dc {
    u8 pad_0x0[0x89];
    u8 flag_0x89;  // 0x89
    u8 pad_0x8a[2];
    CVector2D pos;  // 0x8c
    u8 pad_0x94[0x124 - 0x94];
    u8 flag_0x124;  // 0x124
};

struct UnkSabotoruMovement_l6799dc {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x8e8 - 0x64];
    UnkSabotoruPathState_l6799dc state;  // 0x8e8
};

struct UnkSabotoruOwner_l6799dc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    ReflectedObject* movement;  // 0x1f0
};

// The side search's result as this function holds it: 0x14 bytes.
struct UnkSabotoruSearchOut_l6799dc {
    CVector2D a;
    CVector2D b;
    f32 distance;

    UnkSabotoruSearchOut_l6799dc() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};

// The point the component heads for.
struct UnkSabotoruTarget_l6799dc {
    f32 x, y, z;

    UnkSabotoruTarget_l6799dc& operator=(const UnkBigFistLimit_ovb0050& limit) {
        x = limit.x;
        y = limit.y;
        z = limit.z;
        return *this;
    }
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
    UnkSabotoruTarget_l6799dc target;  // 0x14704
    u8 pad_0x14710[0x60];
    UnkSabotoruRange_l6799dc* range;  // 0x14770
};
static_assert(__builtin_offsetof(UnkSabotoruAI_l6799dc, range) == 0x14770, "layout");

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

static inline bool UnkInRange(f32 center, f32 margin, f32 value) {
    return center - margin <= value && center + margin >= value;
}

// Whether the limit lies within the range's margin of the movement's position.
static inline bool UnkIsNear(UnkSabotoruAI_l6799dc* self, const CVector2D& pos, const UnkBigFistLimit_ovb0050& limit) {
    CVector2D p;
    fn_710007b430(&p, reinterpret_cast<const CVector3D*>(&limit));
    f32 margin = self->range->margin;
    if (!UnkInRange(pos.x, margin, p.x))
        return false;
    if (!UnkInRange(pos.y, margin, p.y))
        return false;
    return true;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71006799dc(UnkSabotoruAI_A3_b75* ai) {
    UnkSabotoruAI_l6799dc* self = reinterpret_cast<UnkSabotoruAI_l6799dc*>(ai);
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

    bool flip = (movement->state.flag_0x124 != 0) ^ (movement->state.flag_0x89 != 0);
    u32 step = self->field_0x70;
    bool resting = self->field_0x94 == 0;
    if (step == static_cast<u32>((step != 0) & resting))
        return false;

    UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(self->follower);
    UnkVec2f_A5 point(0.0f, 0.0f);
    u32 forward;
    bool blocked;
    s32 edge_from = -1;
    s32 edge_to = -1;
    f32 distance = -1.0f;
    UnkSabotoruSearchOut_l6799dc out;

    {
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

        fn_710035e8d8(follower, &from, &to, &dir, &facing, flip, reinterpret_cast<CVector2D*>(&point), &forward, 0.0f,
                      &blocked, reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                      reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&out),
                      std::function<void()>());
    }

    if (UnkIsNear(self, movement->state.pos, second))
        self->target = first;
    else if (UnkIsNear(self, movement->state.pos, first))
        self->target = second;
    else if (flip)
        self->target = second;
    else
        self->target = first;
    return true;
}
