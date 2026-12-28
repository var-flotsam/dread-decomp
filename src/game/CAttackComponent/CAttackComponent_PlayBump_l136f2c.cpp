// CAttackComponent's unit (tools/tu_map.py unit 2706): plays the owner's action of having bumped into its target:
// the end of a crazy track, or one of four actions by the side the target is on, which a track now playing can
// replace. When the action goes out, the owner turns by a quarter or towards its target. Returns whether it went out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "reflected/CAttackComponent.h"
#include "reflected/CCharClassAIComponent.h"
#include "reflected/CCharClassAllowCrazyEndTrack.h"
#include "reflected/CCharClassAttackComponent.h"
#include "reflected/CCharClassCrazyTrack.h"
#include "reflected/CCharClassIgnoreCrazyEndTrack.h"
#include "reflected/CCharClassModifyBumpedActionTrack.h"
#include "reflected/CCharClassPushTrack.h"
#include "reflected/CCharClassTurnTrack.h"
#include "types.h"

#include <math.h>

using base::global::CStrId;
using base::math::CVector2D;
using base::math::Vector3;

struct UnkEntityPos;
base::math::Vector3 fn_7100d7b7dc(const UnkEntityPos* self);

struct UnkBumpMovement_l136f2c {
    u8 pad_0x0[0x58];
    Vector3 facing;  // 0x58
};

struct UnkBumpAI_l136f2c {
    u8 pad_0x0[0x1610];
    CCharClassAIComponent* definition;  // 0x1610
};

// The owner, as far as this function reads it.
struct UnkBumpOwner_l136f2c {
    void** vtable;
    u8 pad_0x8[0x38 - 0x8];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    UnkBumpMovement_l136f2c* movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkBumpAI_l136f2c* ai;  // 0x240
    u8 pad_0x248[0x2c8 - 0x248];
    void* frozen;  // 0x2c8
    u8 pad_0x2d0[0x37c - 0x2d0];
    f32 radius;  // 0x37c
    u8 pad_0x380[0x3c0 - 0x380];
    bool field_0x3c0;

    // Turns the owner to `angle`.
    void vf_0xd8(const Vector3& angle, bool flag) {
        reinterpret_cast<void (*)(UnkBumpOwner_l136f2c*, const Vector3&, bool)>(vtable[0xd8 / 8])(this, angle, flag);
    }
};
static_assert(__builtin_offsetof(UnkBumpOwner_l136f2c, movement) == 0x1f0, "placeholder layout");
static_assert(__builtin_offsetof(UnkBumpOwner_l136f2c, field_0x3c0) == 0x3c0, "placeholder layout");

static inline UnkBumpOwner_l136f2c* Owner(CAttackComponent* self) {
    return reinterpret_cast<UnkBumpOwner_l136f2c*>(self->entity);
}

static inline Vector3 Position(const void* actor) { return fn_7100d7b7dc(static_cast<const UnkEntityPos*>(actor)); }

// `v` rotated by `angles`.
static inline Vector3 Rotated(const Vector3& v, const Vector3& angles) {
    return fn_710007a450(const_cast<Vector3*>(&v), &angles);
}

// Whether the target is on the side of the owner that `facing` points to.
inline bool IsInFront_l136f2c(const Vector3& facing, const Vector3& position, const Vector3& target) {
    return (facing.x > 0.0f && target.x > position.x) || (facing.x <= 0.0f && target.x < position.x);
}

// Whether the side of a bump is the world's, not the owner's.
static inline bool BumpsByWorldSide(UnkBumpOwner_l136f2c* owner) {
    return owner->ai && owner->ai->definition && owner->ai->definition->bumps_by_world_side;
}

static inline bool IsPlaying(UnkAnimationComponent* animation, const base::reflection::CClass* track) {
    return fn_710117b348(animation, track);
}

// The rotation that looks along a direction (fn_710007a7f0 reads the direction in place).
static inline Vector3 AnglesOf(const Vector3& direction) {
    return reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(direction);
}

// Scales `v` to unit length in place.
inline void Normalize_l136f2c(Vector3& v) {
    f32 inverse = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x *= inverse;
    v.y *= inverse;
    v.z *= inverse;
}

// Where the actor is in the plane.
static inline CVector2D PlanarPosition(const UnkBumpOwner_l136f2c* actor) {
    return CVector2D{actor->transform.m[0][3], actor->transform.m[1][3]};
}

// `value` kept between `low` and `high`.
inline f32 Clamped_l136f2c(const f32& value, const f32& low, const f32& high) {
    return value <= low ? low : (value >= high ? high : value);
}

bool fn_7101136f2c(CAttackComponent* self) {
    UnkAnimationComponent* animation = Owner(self)->animation;
    if (!animation)
        return false;

    CStrId action;
    UnkBumpOwner_l136f2c* target =
        reinterpret_cast<UnkBumpOwner_l136f2c*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(Owner(self))));
    if (target) {
        CCharClassAIComponent* ai_def = Owner(self)->ai ? Owner(self)->ai->definition : nullptr;
        if (ai_def && IsPlaying(animation, CCharClassCrazyTrack::refl_GetClass())) {
            if (!IsPlaying(animation, CCharClassPushTrack::refl_GetClass()) &&
                !IsPlaying(animation, CCharClassIgnoreCrazyEndTrack::refl_GetClass())) {
                UnkTrackQuery query = {CCharClassAllowCrazyEndTrack::refl_GetClass(), nullptr, -1.0f};
                fn_710117b08c(animation, &query);
                auto* track = static_cast<CCharClassAllowCrazyEndTrack*>(query.result);
                if (track && track->sAction.data != &g_string_pool->empty) {
                    if (!fn_710117ae38(animation, track->sAction.data->Key(), false))
                        action = static_cast<CCharClassAllowCrazyEndTrack*>(query.result)->sAction;
                } else {
                    if (!fn_710117ae38(animation, ai_def->sCrazyEndAnim.data->Key(), false))
                        action = ai_def->sCrazyEndAnim;
                }
            }
        } else {
            Vector3 position = Position(Owner(self));
            Vector3 target_position = Position(target);
            if (fabsf(target_position.x - position.x) <= Owner(self)->radius) {
                UnkTrackQuery query = {CCharClassModifyBumpedActionTrack::refl_GetClass(), nullptr, -1.0f};
                fn_710117b08c(animation, &query);
                auto* track = static_cast<CCharClassModifyBumpedActionTrack*>(query.result);
                if (target_position.y >= position.y) {
                    if (track)
                        action = track->sOnSuccessUp;
                    else
                        action = self->attack_def->sSuccessUpDefaultAnim;
                } else {
                    if (track)
                        action = track->sOnSuccessDown;
                    else
                        action = self->attack_def->sSuccessDownDefaultAnim;
                }
            }
            if (action.data == &g_string_pool->empty) {
                bool front;
                if (BumpsByWorldSide(Owner(self))) {
                    front = target_position.x <= position.x;
                } else {
                    // Its movement's direction, else its rotation's.
        Vector3 facing = Owner(self)->movement
                             ? Owner(self)->movement->facing
                             : Rotated(Vector3(0.0f, 0.0f, 1.0f), Owner(self)->transform.GetAngle());
                    front = IsInFront_l136f2c(facing, position, target_position);
                }
                UnkTrackQuery query = {CCharClassModifyBumpedActionTrack::refl_GetClass(), nullptr, -1.0f};
                fn_710117b08c(animation, &query);
                auto* track = static_cast<CCharClassModifyBumpedActionTrack*>(query.result);
                if (front) {
                    if (track)
                        action = track->sOnSuccessFrontLeft;
                    else
                        action = self->attack_def->sSuccessFrontDefaultAnim;
                } else {
                    if (track)
                        action = track->sOnSuccessBackRight;
                    else
                        action = self->attack_def->sSuccessBackDefaultAnim;
                }
            }
        }
    }

    if (action.data == &g_string_pool->empty)
        return false;
    if (Owner(self)->frozen && fn_71007f9f20(Owner(self)->frozen))
        return false;

    bool turning = IsPlaying(animation, CCharClassTurnTrack::refl_GetClass());
    if (!UnkSendAction(animation, action.data->Key(), 0xf4061ff25a2163d6, 2, g_action_blend_time_default, AnimTimeRef{AnimTimeOrigin(0), AnimTimeUnit(0), 0.0f},
                       base::global::timeline::AllLayers().bits))
        return false;

    if (!BumpsByWorldSide(Owner(self))) {
        Vector3 position = Position(Owner(self));
        Vector3 target_position = Position(target);
        // Its movement's direction, else its rotation's.
        Vector3 facing = Owner(self)->movement
                             ? Owner(self)->movement->facing
                             : Rotated(Vector3(0.0f, 0.0f, 1.0f), Owner(self)->transform.GetAngle());
        bool front = IsInFront_l136f2c(facing, position, target_position);
        if (facing.x != 0.0f && turning) {
            Vector3 angle = Owner(self)->transform.GetAngle();
            f32 turn = facing.x > 0.0f ? 1.5707964f : -1.5707964f;
            angle.y = front ? turn : -turn;
            Owner(self)->vf_0xd8(angle, true);
        }
    }

    if (self->bRotateToDamagedEntity) {
        CVector2D offset = PlanarPosition(target) - PlanarPosition(Owner(self));
        Vector3 direction(offset.x, offset.y, 0.0f);
        Normalize_l136f2c(direction);
        Vector3 angle = AnglesOf(direction);
        angle.x = Clamped_l136f2c(angle.x, self->fRotateToDamagedEntityMinAngle, self->fRotateToDamagedEntityMaxAngle);
        Owner(self)->vf_0xd8(angle, true);
        angle.x = 0.0f;
        UnkBumpOwner_l136f2c* owner = Owner(self);
        owner->transform.SetAngle(angle);
        owner->field_0x3c0 = true;
    }
    return true;
}
