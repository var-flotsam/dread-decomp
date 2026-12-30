// behaviortree::CChaseTargetAction's unit: the action's update. It finds the point to chase and the place to
// stand at beside it, inside the owner's limits, and the owner's state (moving, standing, turning), then asks the
// owner's navigation to go there at 1 or 0 of its speed, or to stand and look, and keeps what it asked for.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkPointTarget.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "reflected/CCharClassImpactedTrack.h"
#include "reflected/behaviortree/CChaseTargetAction.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;
using behaviortree::CChaseTargetAction;

struct UnkGuiComponent_b0143;
void fn_7101105e24(UnkGuiComponent_b0143* self, bool add, base::global::CStrId* key);

struct UnkChaseAction_ovb0132;
struct UnkChaseSizeFilter_ovb0132;
struct UnkChaseAction_l37b7b4;
struct UnkChaseHit_l37b7b4;
bool fn_710037b5c4(UnkChaseAction_ovb0132* self, void* out);
bool fn_710037b7b4(UnkChaseAction_l37b7b4* self, UnkChaseHit_l37b7b4* out);
bool fn_710037bb64(UnkChaseAction_ovb0132* self, CVector3D* a, f32* b, CVector3D* c);
bool fn_710037a680(UnkChaseAction_ovb0132* self, UnkChaseSizeFilter_ovb0132* filter, u32 arg);

// The id the AI holds while the owner stands and may ignore its next attack time.
extern base::global::CStrId g_unk_71726b5378 __attribute__((visibility("hidden")));

// ---- The objects around the owner ----

// A character's movement.
struct UnkMovement_l37a7e4 {
    void** vtable;
    u8 pad_0x8[0x50];
    Vector3 view_dir;  // 0x58
    u8 pad_0x64[0x95];
    bool field_0xf9;
    u8 pad_0xfa[0x12];
    f32 speed_x;  // 0x10c

    // Slot 118.
    bool vf_0x3b0() { return reinterpret_cast<bool (*)(UnkMovement_l37a7e4*)>(vtable[0x3b0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkMovement_l37a7e4, speed_x) == 0x10c, "UnkMovement_l37a7e4 layout");

// What may override the chase range: the attack in use, or the AI's own.
struct UnkRange_l37a7e4 {
    void** vtable;

    f32 GetDistance() { return reinterpret_cast<f32 (*)(UnkRange_l37a7e4*)>(vtable[0xd8 / 8])(this); }
};

struct UnkAttacks_l37a7e4 {
    u8 pad_0x0[0x1a0];
    UnkChaseSizeFilter_ovb0132* current;  // 0x1a0
};

// The AI's definition of the chase.
struct UnkChaseDef_l37a7e4 {
    void** vtable;

    f32 vf_0x98(void* owner) {
        return reinterpret_cast<f32 (*)(UnkChaseDef_l37a7e4*, void*)>(vtable[0x98 / 8])(this, owner);
    }
};

struct UnkChaseAI_l37a7e4 {
    void** vtable;
    u8 pad_0x8[0x1138];
    u32 range_kind;  // 0x1140
    u8 pad_0x1144[0x4];
    UnkChaseSizeFilter_ovb0132* range;  // 0x1148
    u8 pad_0x1150[0x3a4];
    f32 field_0x14f4;
    u8 pad_0x14f8[0x118];
    UnkChaseDef_l37a7e4* chase;  // 0x1610
    u8 pad_0x1618[0x14518 - 0x1618];
    s32 action_state;  // 0x14518
    u8 pad_0x1451c[0x170];
    f32 random_center;  // 0x1468c

    // The limits the owner has to stay between, if any (slot 188).
    bool GetLimits(f32* a, f32* b) {
        return reinterpret_cast<bool (*)(UnkChaseAI_l37a7e4*, f32*, f32*)>(vtable[0x5e0 / 8])(this, a, b);
    }
};
static_assert(__builtin_offsetof(UnkChaseAI_l37a7e4, range_kind) == 0x1140, "UnkChaseAI_l37a7e4 layout");
static_assert(__builtin_offsetof(UnkChaseAI_l37a7e4, field_0x14f4) == 0x14f4, "UnkChaseAI_l37a7e4 layout");
static_assert(__builtin_offsetof(UnkChaseAI_l37a7e4, chase) == 0x1610, "UnkChaseAI_l37a7e4 layout");
static_assert(__builtin_offsetof(UnkChaseAI_l37a7e4, random_center) == 0x1468c, "UnkChaseAI_l37a7e4 layout");

// ---- The navigation requests ----

struct UnkNavRequest_l37a7e4 {
    void** vtable;
    Vector3 dir;  // 0x8
    bool has_dir;
    u8 pad_0x15[0x3];
    f32 speed;  // 0x18
    bool has_speed;
    u8 pad_0x1d[0x3];
    void* context;            // 0x20
    void (*callback)(void*);  // 0x28
    bool has_callback;        // 0x30
    u8 pad_0x31[0x3];
    u32 kind;  // 0x34

    void SetDir(const Vector3& value) {
        dir = value;
        has_dir = true;
    }
    void SetSpeed(f32 value) {
        speed = value;
        has_speed = true;
    }
};

// To stand and look.
struct UnkStandRequest_l37a7e4 : UnkNavRequest_l37a7e4 {
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;

    UnkStandRequest_l37a7e4() {
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
    }
};

// To go to a point.
struct UnkGotoRequest_l37a7e4 : UnkNavRequest_l37a7e4 {
    f32 field_0x38;
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue target;  // 0x70
    bool has_target;      // 0x88

    UnkGotoRequest_l37a7e4() {
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        target = base::reflection::refl_EmptyValue();
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        field_0x6a = false;
        field_0x58 = false;
        has_target = false;
        kind = 1;
    }
    ~UnkGotoRequest_l37a7e4() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }

    // Stores the point as the target: in place when the target already holds a compatible type.
    void SetTarget(const UnkPointTarget& point) {
        has_target = true;
        const CType* type = fn_7100701c54();
        const CType* current = target.type;
        if (current && target.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&target, type, &point);
        } else {
            fn_71000a1c60(&target);
            fn_71000a18d4(&target, type, &point, false);
        }
    }
};

// ---- Arithmetic ----

inline f32 Min_l37a7e4(f32 a, f32 b) { return a > b ? b : a; }
inline f32 Max_l37a7e4(f32 a, f32 b) { return a > b ? a : b; }

inline f32 Clamp(f32 v, f32 lo, f32 hi) { return v <= lo ? lo : (v >= hi ? hi : v); }
inline bool IsNearZero(const CVector3D& v) { return IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f) && IsNear(v.z, 0.0f); }
// Whether `a` lies within `margin` of `b`.
inline bool IsWithin_l37a7e4(f32 a, f32 b, f32 margin) { return a - margin <= b && a + margin >= b; }

// ---- The action ----

enum { kMoving = 1, kStanding = 2, kTurning = 3 };

inline UnkActor* Owner(CChaseTargetAction* self) { return reinterpret_cast<UnkActor*>(self->entity); }
inline UnkChaseAI_l37a7e4* OwnerAI(UnkActor* owner) { return static_cast<UnkChaseAI_l37a7e4*>(owner->field_0x240); }

// The action's state in a view of its own: the last test of it in the update reads it again, which it only does
// through another type than the tests before.
struct UnkChaseState_l37a7e4 {
    u8 pad_0x0[0x60];
    s32 state;  // 0x60
};
inline bool IsState(const UnkChaseState_l37a7e4* self, s32 state) { return self->state == state; }

// Changes what the owner does, and tells its AI.
inline void SetState(CChaseTargetAction* self, s32 state) {
    if (self->field_0x60 == state)
        return;
    if (UnkActor* owner = Owner(self)) {
        if (UnkChaseAI_l37a7e4* ai = OwnerAI(owner)) {
            ai->action_state = state;
            if (state == kStanding && self->bUseRandomCenter && self->field_0x60 != kStanding)
                fn_71010fa828(reinterpret_cast<UnkAIComponent*>(ai));
        }
    }
    self->field_0x5c = 0.0f;
    self->field_0x60 = state;
}

inline const CVector3D& AsVector(const UnkSluggerPos& position) {
    return reinterpret_cast<const CVector3D&>(position);
}

inline CVector3D Position_l37a7e4(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// Which side of the owner the chase point is on, along x.
inline Vector3 TargetSide(CChaseTargetAction* self) {
    Vector3 side(0.0f, 0.0f, 0.0f);
    if (Owner(self) && fn_7100d7c990(Owner(self))) {
        f32 offset =
            self->bFaceObstacleFreeTargetSide ? self->field_0xc0.x
                                              : (self->field_0xd0 - Position_l37a7e4(Owner(self))).x;
        side = offset > 0.0f ? Vector3(1.0f, 0.0f, 0.0f) : Vector3(-1.0f, 0.0f, 0.0f);
    }
    return side;
}

// How far from the chase point to stand: what the range or else the definition asks for, or a place between the
// least and the greatest distance when that is nothing.
inline f32 ChaseDistance(CChaseTargetAction* self) {
    UnkActor* owner = Owner(self);
    UnkChaseAI_l37a7e4* ai = OwnerAI(owner);
    UnkChaseDef_l37a7e4* chase = ai ? ai->chase : nullptr;
    UnkAttacks_l37a7e4* attacks = reinterpret_cast<UnkAttacks_l37a7e4*>(owner->field_0x278);
    UnkChaseSizeFilter_ovb0132* range = attacks ? attacks->current : nullptr;
    if (!range)
        range = ai ? ai->range : nullptr;
    f32 desired = range ? reinterpret_cast<UnkRange_l37a7e4*>(range)->GetDistance() : chase->vf_0x98(owner);
    if (desired <= 0.0f && self->field_0x70) {
        f32 min = self->field_0x68;
        f32 max = self->field_0x6c;
        if (min >= 0.0f) {
            if (max >= 0.0f)
                desired = self->bUseRandomCenter ? ai->random_center : min + (max - min) * 0.5f;
            else
                desired = min + Owner(self)->field_0x37c;
        } else {
            f32 radius = Owner(self)->field_0x37c;
            if (max >= 0.0f)
                desired = max - radius;
        }
    }
    return desired;
}

// The direction the owner looks in, or none.
inline void GetViewDir(const UnkMovement_l37a7e4* movement, Vector3& out) {
    if (movement)
        out = movement->view_dir;
    else
        out = Vector3(0.0f, 0.0f, 0.0f);
}

u32 fn_710037a7e4(CChaseTargetAction* self, f32 dt) {
    self->field_0x5c += dt;
    UnkActor* owner = Owner(self);
    if (!owner)
        return 2;

    UnkChaseAI_l37a7e4* ai = OwnerAI(owner);
    UnkNavigation* navigation = ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai)) : nullptr;
    UnkChaseDef_l37a7e4* chase = ai ? ai->chase : nullptr;
    UnkAnimationComponent* animation =
        Owner(self) ? static_cast<UnkAnimationComponent*>(Owner(self)->field_0x220) : nullptr;
    UnkAttacks_l37a7e4* attacks =
        Owner(self) ? reinterpret_cast<UnkAttacks_l37a7e4*>(Owner(self)->field_0x278) : nullptr;
    UnkMovement_l37a7e4* movement = Owner(self) ? static_cast<UnkMovement_l37a7e4*>(Owner(self)->field_0x1f0) : nullptr;
    UnkActor* target = Owner(self) ? fn_7100d7c990(Owner(self)) : nullptr;
    UnkChaseSizeFilter_ovb0132* range = attacks ? attacks->current : nullptr;
    if (!range)
        range = ai ? ai->range : nullptr;
    if (!ai || !chase || !target)
        return 2;

    f32 target_x = self->field_0xd0.x;
    f32 owner_x = Owner(self)->field_0x44;
    if (fn_710117b348(animation, fn_7100d2b3a8()))
        SetState(self, kTurning);
    else if (self->field_0x60 == kTurning)
        SetState(self, kStanding);

    UnkChaseAction_ovb0132* action = reinterpret_cast<UnkChaseAction_ovb0132*>(self);
    fn_710037b5c4(action, &self->field_0x70);
    if (self->bFaceObstacleFreeTargetSide) {
        fn_710037b7b4(reinterpret_cast<UnkChaseAction_l37b7b4*>(self),
                      reinterpret_cast<UnkChaseHit_l37b7b4*>(&self->field_0x78));
        fn_710037bb64(action, &self->field_0xc0, &self->field_0xcc, &self->field_0xd0);
    } else {
        self->field_0xd0 = Position_l37a7e4(fn_7100d7c990(Owner(self)) ? fn_7100d7c990(Owner(self)) : Owner(self));
    }
    Vector3 side = TargetSide(self);
    fn_710037a680(action, range, ai->range_kind);

    // The goal: that far from the chase point, on the owner's side, inside the owner's limits.
    f32 desired = ChaseDistance(self);
    CVector3D goal = self->field_0xd0 + -reinterpret_cast<const CVector3D&>(side) * desired;
    goal.y = self->field_0xd0.y;
    f32 limit_a = 0.0f;
    f32 limit_b = 0.0f;
    if (ai->GetLimits(&limit_a, &limit_b)) {
        goal.x = goal.x <= Min_l37a7e4(limit_a, limit_b)
                     ? Min_l37a7e4(limit_a, limit_b)
                     : (goal.x >= Max_l37a7e4(limit_a, limit_b) ? Max_l37a7e4(limit_a, limit_b) : goal.x);
    }

    Vector3 view;
    CVector3D look = Normalized(CVector3D{(self->field_0xd0 - AsVector(fn_71011008a8(ai, 0))).x, 0.0f, 0.0f});
    f32 distance = fabsf(self->field_0xd0.x - Owner(self)->field_0x44);

    const f32 facing = Dot(look, reinterpret_cast<const CVector3D&>(side));
    // Whether the goal is past either end of the path.
    f32 path_start = 0.0f;
    f32 path_end = 0.0f;
    bool before_start = false;
    bool after_end = false;
    if (CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &path_start) &&
        fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &path_end)) {
        if (goal.x < path_start)
            before_start = true;
        if (goal.x > path_end)
            after_end = true;
    }

    view = Vector3(look.x, look.y, look.z);
    CVector3D move = {0.0f, 0.0f, 0.0f};
    f32 speed = 1.0f;
    // Standing: the owner starts to move when it is far enough from the goal, or from the chase point.
    while (self->field_0x60 == kStanding) {
        if (self->field_0x70) {
            f32 x = Owner(self)->field_0x44;
            if ((before_start && IsWithin_l37a7e4(fabsf(path_start - x), 0.0f, 1.0f)) ||
                (after_end && IsWithin_l37a7e4(fabsf(path_end - x), 0.0f, 1.0f)))
                break;
            if (!(fabsf(goal.x - x) > self->field_0x64)) {
                if (!(self->bGotoMovingIfNotInFrustum && fabsf(desired - distance) > self->field_0x64 &&
                      ai->field_0x14f4 == 0.0f))
                    break;
                SetState(self, kMoving);
            } else {
                SetState(self, kMoving);
            }
        } else {
            if (!(distance > self->field_0x64 * 2.0f))
                break;
            SetState(self, kMoving);
        }
    }

    if (self->field_0x60 == kMoving) {
        f32 max;
        f32 min;
        if (range) {
            min = self->field_0x68;
            max = self->field_0x6c;
        } else {
            max = desired + self->field_0x64;
            min = desired - self->field_0x64;
        }
        f32 margin = self->fMovingToIdleLimitsOffset;
        if (min >= 0.0f && max >= 0.0f && margin > 0.0f) {
            f32 span = max - min;
            if (span < margin * 3.0f)
                margin = span * 0.33f;
        }

        f32 x = Owner(self)->field_0x44;
        if ((before_start && IsWithin_l37a7e4(fabsf(path_start - x), 0.0f, 1.0f)) ||
            (after_end && IsWithin_l37a7e4(fabsf(path_end - x), 0.0f, 1.0f))) {
            SetState(self, kStanding);
        } else if (fabsf(goal.x - x) <= self->field_0x64) {
            SetState(self, kStanding);
        } else if (!(facing < 0.0f)) {
            f32 reached = self->field_0x64;
            if ((desired > 0.0f && distance - reached > desired) || (max >= 0.0f && distance > max - margin)) {
                move = look;
            } else {
                move = -look;
                if (!((desired > 0.0f && distance + reached < desired) || (min >= 0.0f && distance < min + margin))) {
                    move = CVector3D{0.0f, 0.0f, 0.0f};
                    SetState(self, kStanding);
                }
            }
        }

        // The target is about to jump over the owner: wait for it.
        if (self->bAllowTargetToJumpOver && ((look.x > 0.0f && goal.x < Owner(self)->field_0x44) ||
                                             (look.x < 0.0f && goal.x > Owner(self)->field_0x44))) {
            UnkMovement_l37a7e4* other = static_cast<UnkMovement_l37a7e4*>(target->field_0x1f0);
            if (other && other->field_0xf9 &&
                ((look.x > 0.0f && other->speed_x < 0.0f) || (look.x < 0.0f && other->speed_x > 0.0f))) {
                UnkAnimationComponent* other_animation = static_cast<UnkAnimationComponent*>(target->field_0x220);
                if (!(other_animation && fn_710117b348(other_animation, CCharClassImpactedTrack::refl_GetClass())) &&
                    !(target->field_0x200 && reinterpret_cast<UnkMovement_l37a7e4*>(target->field_0x200)->vf_0x3b0())) {
                    f32 gap = fabsf(owner_x - target_x);
                    speed = 0.0f;
                    if (gap >= self->field_0x68 && gap <= self->field_0x6c)
                        SetState(self, kStanding);
                }
            }
        }
    } else if (self->field_0x60 != kTurning) {
        speed = 0.0f;
    }

    if (IsState(reinterpret_cast<const UnkChaseState_l37a7e4*>(self), kStanding) && self->bIgnoreNextAttackTimeOnIdle)
        fn_7101105e24(reinterpret_cast<UnkGuiComponent_b0143*>(ai), true, &g_unk_71726b5378);
    else
        fn_7101105e24(reinterpret_cast<UnkGuiComponent_b0143*>(ai), false, &g_unk_71726b5378);

    // Without a direction to look in, or with nothing to do, the owner keeps the one it has.
    if (IsNearZero(look))
        GetViewDir(movement, view);
    if (self->bMaintainViewDirOnReached && !self->field_0x70 && IsNearZero(move) && IsNear(speed, 0.0f))
        GetViewDir(movement, view);
    if (!navigation)
        return 2;

    if (self->field_0x60 == kStanding) {
        UnkStandRequest_l37a7e4 request;
        request.SetSpeed(0.0f);
        request.SetDir(view);
        fn_71006f4b0c(navigation, &request, 1);
        if (self->bUseRandomCenter)
            fn_71010fa828(reinterpret_cast<UnkAIComponent*>(ai));
    } else {
        UnkGotoRequest_l37a7e4 request;
        request.SetSpeed(speed);
        request.SetDir(view);
        request.SetTarget(UnkPointTarget(reinterpret_cast<const Vector3&>(goal)));
        request.field_0x3d = false;
        request.field_0x3e = true;
        fn_71006f4b0c(navigation, &request, 1);
    }
    self->field_0x2c = speed;
    reinterpret_cast<Vector3&>(self->field_0x30) = view;
    self->field_0x3c = goal;
    return 2;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
