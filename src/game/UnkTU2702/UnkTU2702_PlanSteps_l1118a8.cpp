// UnkTU2702 (CAIComponent's unit): while the movement is in state 1 and +0x14504 is negative, divides a distance by
// fn_71010ff140's length into a whole number of parts, and keeps that count and how far a part is stretched when
// both are within the limits at +0x1610.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <functional>
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU2523.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAIPathFollower {
    u8 pad_0x0[0x8];
    u32 count;
    u8 pad_0xc[0x20];
    u8 flag;

    bool IsReady() const { return count != (u32)((count != 0) & !flag); }
};

struct UnkNavRecord_l1118a8 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
};

struct UnkNavList_l1118a8 {
    u8 pad_0x0[0x10];
    UnkNavRecord_l1118a8* field_0x10;
};

struct UnkNavRecords_l1118a8 {
    UnkNavList_l1118a8* field_0x0;
    void* field_0x8;

    bool IsSet() const {
        return field_0x0 && field_0x0->field_0x10 && field_0x0->field_0x10->field_0x10 == 1 && field_0x8;
    }
};

struct UnkNavigation_l1118a8 {
    u8 pad_0x0[0x40];
    CVector3D field_0x40;
    u8 pad_0x4c[0x64];
    UnkNavRecords_l1118a8* field_0xb0;
};

struct UnkMovement_l1118a8 {
    u8 pad_0x0[0x58];
    CVector3D field_0x58;
    u8 pad_0x64[0x90d];
    u8 field_0x971;
    u8 pad_0x972[0x2];
    CVector2D pos;  // 0x974
    u8 pad_0x97c[0x90];
    u8 field_0xa0c;
    u8 pad_0xa0d[0x1b];
    u32 field_0xa28;
    u8 field_0xa2c[0x100];  // an UnkObject_0x100
};
static_assert(__builtin_offsetof(UnkMovement_l1118a8, field_0xa0c) == 0xa0c, "layout");
static_assert(__builtin_offsetof(UnkMovement_l1118a8, field_0xa2c) == 0xa2c, "layout");

struct UnkOwner_l1118a8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 placement;  // 0x38
    u8 pad_0x78[0x1a0];
    UnkMovement_l1118a8* movement;  // 0x218
    u8 pad_0x220[0x78];
    UnkNavigation_l1118a8* navigation;  // 0x298
};

// The part of an UnkObject_0x100 used here: a point at +0x4.
struct UnkObjectView_l1118a8 {
    u32 field_0x0;
    CVector2D pos;
};

struct UnkStepParams_l1118a8 {
    u8 pad_0x0[0x41a];
    bool field_0x41a;
    u8 pad_0x41b;
    f32 min_count;  // 0x41c
    f32 max_count;  // 0x420
    f32 min_ratio;  // 0x424
    f32 max_ratio;  // 0x428
};

struct UnkSteps_l1118a8 {
    s32 count;
    f32 ratio;
    CVector2D target;
};

struct UnkStepAI_l1118a8 {
    u8 pad_0x0[0x30];
    UnkOwner_l1118a8* owner;
    u8 pad_0x38[0x30];
    UnkAIPathFollower follower;  // 0x68
    u8 pad_0x98[0x1578];
    UnkStepParams_l1118a8* params;  // 0x1610
    u8 pad_0x1618[0x12ee8];
    UnkSteps_l1118a8 steps;  // 0x14500
};
static_assert(__builtin_offsetof(UnkStepAI_l1118a8, params) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkStepAI_l1118a8, steps) == 0x14500, "layout");

struct UnkSpeedSelf_h;
f32 fn_71010ff140(UnkSpeedSelf_h* self);

inline CVector3D MakeVector_l1118a8(f32 x, f32 y, f32 z) {
    return {x, y, z};
}

inline f32 Min_l1118a8(const f32& a, const f32& b) {
    return b < a ? b : a;
}

inline bool IsNearDistance_l1118a8(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

void fn_71011118a8(UnkStepAI_l1118a8* self) {
    UnkStepParams_l1118a8* params = self->params;
    if (!params || !params->field_0x41a)
        return;
    UnkMovement_l1118a8* movement = self->owner->movement;
    if (!movement)
        return;
    f32 min_count = params->min_count;
    f32 max_count = params->max_count;
    f32 min_ratio = params->min_ratio;
    f32 max_ratio = params->max_ratio;
    if (fn_71010cc3a4(movement) != 1)
        return;
    UnkSteps_l1118a8& steps = self->steps;
    if (!(steps.ratio < 0.0f))
        return;

    f32 distance = FLT_MAX;
    UnkOwner_l1118a8* owner = self->owner;
    if (UnkNavigation_l1118a8* nav = owner->navigation) {
        if (nav->field_0xb0->IsSet()) {
            CVector2D from;
            {
                base::math::Vector3 position = fn_7100d7c7a0(reinterpret_cast<const UnkEntityCollided*>(owner));
                fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&position));
            }
            UnkAIPathFollower* follower = &self->follower;
            CVector2D point = {0.0f, 0.0f};
            s32 first = -1;
            s32 second = -1;
            f32 left = 0.0f;
            bool mirrored = (movement->field_0xa0c != 0) ^ (movement->field_0x971 != 0);
            bool blocked = false;
            UnkAIPathSearchOut out;
            CVector3D goal = {nav->field_0x40.x, nav->field_0x40.y, nav->field_0x40.z};
            CVector2D to;
            fn_710007b430(&to, &goal);
            CVector2D dir_a;
            fn_710007b430(&dir_a, &movement->field_0x58);
            const base::math::Matrix44& m = fn_710002614c(&self->owner->placement);
            CVector2D dir_b;
            CVector3D forward = MakeVector_l1118a8(m.m[2], m.m[6], m.m[10]);
            fn_710007b430(&dir_b, &forward);
            fn_710035e8d8(follower, &from, &to, &dir_a, &dir_b, mirrored, &point,
                          reinterpret_cast<u32*>(&mirrored), 1.7446744e19f, &blocked, reinterpret_cast<f32*>(&first),
                          reinterpret_cast<f32*>(&second), reinterpret_cast<u32*>(&left), &out,
                          std::function<void()>());
            distance = left;
        }
    }
    if (movement->field_0xa28) {
        UnkObject_0x100 tracked(*reinterpret_cast<const UnkObject_0x100*>(movement->field_0xa2c));
        const CVector2D& pos = reinterpret_cast<const UnkObjectView_l1118a8&>(tracked).pos;
        steps.target.x = pos.x;
        steps.target.y = pos.y;
        f32 dx = pos.x - movement->pos.x;
        f32 dy = pos.y - movement->pos.y;
        distance = Min_l1118a8(distance, sqrtf(dx * dx + dy * dy + 0.0f));
    }

    if (!IsNearDistance_l1118a8(distance, FLT_MAX)) {
        f32 t = distance / fn_71010ff140(reinterpret_cast<UnkSpeedSelf_h*>(self));
        if (t >= min_count && t <= max_count) {
            s32 up = (s32)ceilf(t);
            s32 down = (s32)floorf(t);
            f32 up_ratio = t / up;
            f32 up_error = fabsf(1.0f - up_ratio);
            s32 count = down;
            f32 ratio = 1.0f;
            f32 error = FLT_MAX;
            if (down >= 1) {
                ratio = t / down;
                error = fabsf(ratio - 1.0f);
            }
            if (up_error < error) {
                count = up;
                ratio = up_ratio;
            }
            steps.count = count;
            steps.ratio = ratio;
            if (!(ratio >= min_ratio && ratio <= max_ratio)) {
                steps.count = 0;
                steps.ratio = -1.0f;
            }
        }
    } else if (steps.count > 0) {
        --steps.count;
    }
}
