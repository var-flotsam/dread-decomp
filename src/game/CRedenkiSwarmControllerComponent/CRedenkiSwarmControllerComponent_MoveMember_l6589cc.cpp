// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py, unit 977): steers one swarm member towards its
// place in the group: turns its heading (in 1/255 turns at +0x168) towards the place, at most the
// controller's turn rate, eases its speed (+0x160) and moves it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/StartColorFadeFromToOverTime.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_710164a3fc;

struct UnkRedenkiGroup_l6589cc {
    u8 pad_0x0[0x44];
    f32 spread;  // 0x44
    u8 pad_0x48[0x88 - 0x48];
    Vector3 direction;  // 0x88
};

struct UnkRedenkiMember_l6589cc {
    u8 pad_0x0[0x10];
    UnkRedenkiGroup_l6589cc* group;  // 0x10
    u8 pad_0x18[0x38 - 0x18];
    Vector3 direction;  // 0x38
    f32 scale;  // 0x44
    u8 pad_0x48[0x64 - 0x48];
    f32 field_0x64;
    u8 pad_0x68[0x160 - 0x68];
    f32 speed;  // 0x160
    u8 pad_0x164[4];
    f32 heading;  // 0x168
};

struct UnkRedenkiTuning_l6589cc {
    u8 pad_0x0[0x46c];
    f32 farDistance;  // 0x46c
    u8 pad_0x470[0x494 - 0x470];
    f32 minMoveRatio;  // 0x494
    f32 maxMoveRatio;  // 0x498
};

struct UnkRedenkiController_l6589cc {
    void** vtable;
    u8 pad_0x8[0x560 - 0x8];
    UnkRedenkiTuning_l6589cc* tuning;  // 0x560

    f32 MaxSpeed() { return reinterpret_cast<f32 (*)(UnkRedenkiController_l6589cc*)>(vtable[0x208 / 8])(this); }
    f32 Acceleration() { return reinterpret_cast<f32 (*)(UnkRedenkiController_l6589cc*)>(vtable[0x210 / 8])(this); }
    f32 TurnRate(f32 angle) {
        return reinterpret_cast<f32 (*)(UnkRedenkiController_l6589cc*, f32)>(vtable[0x340 / 8])(this, angle);
    }
};
static_assert(__builtin_offsetof(UnkRedenkiController_l6589cc, tuning) == 0x560, "UnkRedenkiController_l6589cc layout");

// s times v, the scalar first as the original multiplies it.
inline Vector3 Scaled_l6589cc(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline Vector3 Moved_l6589cc(const Vector3& offset, const UnkVec3Result& center) {
    return Vector3(offset.x + center.x, offset.y + center.y, offset.z + center.z);
}

// v between low and high.
static inline f32 Clamp_l6589cc(f32 v, f32 low, f32 high) {
    if (v <= low)
        return low;
    return v >= high ? high : v;
}

// The same clamp taking its values by reference, as the original's code for the speed factor shows.
inline f32 ClampRef_l6589cc(const f32& v, const f32& low, const f32& high) {
    if (v <= low)
        return low;
    return v >= high ? high : v;
}

// The angle between two directions, both normalised with a small bias.
inline f32 AngleBetween_l6589cc(const Vector3& a, const Vector3& b) {
    f32 cosine = Dot(Normalized(a), Normalized(b));
    cosine = !(cosine >= 1.0f) ? cosine : 1.0f;
    cosine = !(cosine < -1.0f) ? cosine : -1.0f;
    return acosf(cosine);
}

static inline s32 Sign_l6589cc(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

void fn_71006589cc(UnkRedenkiController_l6589cc* self, f32 dt, UnkRedenkiMember_l6589cc* member) {
    f32 farDistance = self->tuning->farDistance;
    UnkRedenkiGroup_l6589cc* group = member->group;
    f32 spread = group->spread;
    UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
    UnkVec3Result center = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(group));
    Vector3 target = Moved_l6589cc(Scaled_l6589cc(spread, member->direction) * member->scale, center);
    f32 offset = fabsf(target.x - pos.x) + fabsf(target.y - pos.y);
    if (offset + 0.001f >= 0.0f && offset - 0.001f <= 0.0f)
        return;

    f32 dx = target.x - pos.x;
    f32 dy = target.y - pos.y;
    f32 current = member->heading;
    f32 facingAngle = current * 6.2831855f / 255.0f;
    Vector3 facing = RotateVec3AboutZ(g_unk_710164a3fc, facingAngle);
    Vector3 toTarget(dx, dy, 0.0f);
    f32 distance = Length(toTarget);
    Vector3 dir = toTarget * (1.0f / distance);
    Vector3 groupDir = group->direction;
    f32 along = Dot(dir, groupDir);
    if (along < 0.0f) {
        f32 side = Sign_l6589cc(dir.x * groupDir.y - dir.y * groupDir.x);
        f32 angle = 3.1415927f - AngleBetween_l6589cc(dir, groupDir);
        angle = !(angle >= 0.7853982f) ? angle : 0.7853982f;
        dir = RotateVec3AboutZ(groupDir, -(angle * side));
    }

    f32 turnRate = self->TurnRate(AngleBetween_l6589cc(dir, facing));
    f32 heading = AngleBetween_l6589cc(dir, Vector3(1.0f, 0.0f, 0.0f));
    if (dir.y < 0.0f)
        heading = 6.2831855f - heading;
    heading = heading * 255.0f / 6.2831855f;
    f32 turn = heading - current;
    if (turn > 128.0f)
        turn -= 256.0f;
    else if (turn < -128.0f)
        turn += 256.0f;
    f32 maxTurn = turnRate * dt;
    if (!(fabsf(turn) < fabsf(maxTurn))) {
        f32 turned = current + fabsf(maxTurn) * Sign_l6589cc(turn);
        turned = turned < 0.0f ? turned + 256.0f : turned;
        heading = turned > 256.0f ? turned - 256.0f : turned;
    }

    f32 factor;
    if (along < 0.0f)
        factor = 0.5f;
    else
        factor = ClampRef_l6589cc(distance / farDistance, 0.5f, 1.0f);
    f32 wanted = factor * self->MaxSpeed();
    f32 speed = member->speed;
    f32 maxChange = fabsf(self->Acceleration() * dt);
    if (!(maxChange > fabsf(wanted - speed)))
        wanted = speed + maxChange * Sign_l6589cc(wanted - speed);

    f32 move = wanted * dt;
    if (farDistance < distance) {
        if (along < 0.0f)
            move *= 0.9f;
        else
            move *= 1.1f;
    }
    Vector3 forward = RotateVec3AboutZ(g_unk_710164a3fc, facingAngle);
    if (move > distance)
        move = distance;
    Vector3 step = Scaled_l6589cc(move, forward);
    pos.x = step.x + pos.x;
    pos.y = step.y + pos.y;
    pos.z = step.z + pos.z;
    f32 maxMove = self->MaxSpeed() * dt;
    if (maxMove > 0.0f) {
        member->field_0x64 =
            Clamp_l6589cc(move / maxMove, self->tuning->minMoveRatio, self->tuning->maxMoveRatio);
    }
    fn_710074566c(reinterpret_cast<UnkUnit2560Element*>(member), &pos.x);
    member->heading = heading;
    member->speed = wanted;
    fn_71007456fc(reinterpret_cast<UnkUnit2560Element*>(member), heading);
}
