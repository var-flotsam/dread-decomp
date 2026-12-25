// behaviortree::CShakernautChaseTargetAction's unit: the action's update. It picks the distance to keep to the
// target, a goal at that distance inside the owner's limits, and the owner's state (moving, standing, turning),
// then asks the owner's navigation to go to the goal at 1 or 0 of its speed, or to stand and look, and keeps
// what it asked for. Names and layouts are placeholders, but for the reflected class's members.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
#include "game/UnkSluggerPos.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "reflected/behaviortree/CShakernautChaseTargetAction.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;
using behaviortree::CShakernautChaseTargetAction;

struct UnkGuiComponent_b0143;
void fn_7101105e24(UnkGuiComponent_b0143* self, bool add, base::global::CStrId* key);

const base::reflection::CClass* fn_7100c372f8();  // CCharClassImpactedTrack::refl_GetClass

extern void* g_unk_7101a25b60[];
// The id the AI holds while the owner stands and may ignore its next attack time.
extern base::global::CStrId g_unk_7172705e78 __attribute__((visibility("hidden")));

// ---- The objects around the owner ----

struct UnkBounds_l6aab74 {
    CVector3D min;
    CVector3D max;

    f32 Width() const { return max.x - min.x; }
};

// A movement's collision shape, with its transform.
struct UnkShape_l6aab74 {
    void** vtable;
    u8 transform[1];

    // The shape's box in the world (slot 5).
    UnkBounds_l6aab74 GetBounds() {
        return reinterpret_cast<UnkBounds_l6aab74 (*)(UnkShape_l6aab74*, const void*)>(vtable[0x28 / 8])(this,
                                                                                                          transform);
    }
};

struct UnkCollider_l6aab74 {
    u8 pad_0x0[0x158];
    UnkShape_l6aab74* shape;  // 0x158
};

// A character's movement.
struct UnkMovement_l6aab74 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x50];
    Vector3 view_dir;  // 0x58
    u8 pad_0x64[0x95];
    bool field_0xf9;
    u8 pad_0xfa[0x12];
    f32 speed_x;  // 0x10c
    u8 pad_0x110[0x2a8];
    UnkCollider_l6aab74* collider;          // 0x3b8
    UnkCollider_l6aab74* changed_collider;  // 0x3c0

    UnkShape_l6aab74* GetShape() {
        UnkCollider_l6aab74* used = changed_collider ? changed_collider : collider;
        return used ? used->shape : nullptr;
    }
    // Slot 118.
    bool vf_0x3b0() {
        return reinterpret_cast<bool (*)(UnkMovement_l6aab74*)>((*reinterpret_cast<void***>(this))[0x3b0 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l6aab74, changed_collider) == 0x3c0, "UnkMovement_l6aab74 layout");

// What may override the chase range: the attack in use, or the AI's own.
struct UnkRange_l6aab74 {
    void** vtable;

    void vf_0xb8(u32 kind, f32* min, f32* max) {
        reinterpret_cast<void (*)(UnkRange_l6aab74*, u32, f32*, f32*)>(vtable[0xb8 / 8])(this, kind, min, max);
    }
    f32 GetDistance() { return reinterpret_cast<f32 (*)(UnkRange_l6aab74*)>(vtable[0xd8 / 8])(this); }
};

struct UnkAttacks_l6aab74 {
    u8 pad_0x0[0x1a0];
    UnkRange_l6aab74* current;  // 0x1a0
};

// The AI's definition of the chase.
struct UnkChaseDef_l6aab74 {
    void** vtable;
    u8 pad_0x8[0x11c];
    f32 reached_distance;  // 0x124

    void vf_0x90(void* owner, f32* min, f32* max) {
        reinterpret_cast<void (*)(UnkChaseDef_l6aab74*, void*, f32*, f32*)>(vtable[0x90 / 8])(this, owner, min, max);
    }
    f32 vf_0x98(void* owner) {
        return reinterpret_cast<f32 (*)(UnkChaseDef_l6aab74*, void*)>(vtable[0x98 / 8])(this, owner);
    }
};

struct UnkChaseAI_l6aab74 {
    void** vtable;
    u8 pad_0x8[0x37];
    bool field_0x3f;
    u8 pad_0x40[0x28];
    u8 area[0x10d8];  // 0x68
    u32 range_kind;   // 0x1140
    u8 pad_0x1144[0x4];
    UnkRange_l6aab74* range;  // 0x1148
    u8 pad_0x1150[0x3a4];
    f32 field_0x14f4;
    u8 pad_0x14f8[0x118];
    UnkChaseDef_l6aab74* chase;  // 0x1610
    u8 pad_0x1618[0x14518 - 0x1618];
    s32 action_state;  // 0x14518

    // The limits the owner has to stay between, if any (slot 188).
    bool GetLimits(f32* a, f32* b) {
        return reinterpret_cast<bool (*)(UnkChaseAI_l6aab74*, f32*, f32*)>(vtable[0x5e0 / 8])(this, a, b);
    }
};
static_assert(__builtin_offsetof(UnkChaseAI_l6aab74, range_kind) == 0x1140, "UnkChaseAI_l6aab74 layout");
static_assert(__builtin_offsetof(UnkChaseAI_l6aab74, field_0x14f4) == 0x14f4, "UnkChaseAI_l6aab74 layout");
static_assert(__builtin_offsetof(UnkChaseAI_l6aab74, chase) == 0x1610, "UnkChaseAI_l6aab74 layout");

// ---- The navigation requests ----

struct UnkNavRequest_l6aab74 {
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
struct UnkStandRequest_l6aab74 : UnkNavRequest_l6aab74 {
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;

    UnkStandRequest_l6aab74() {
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

// A point to go to (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l6aab74 {
    void** vtable;
    CVector3D point;

    explicit UnkPointTarget_l6aab74(const CVector3D& point) : vtable(g_unk_7101a25b60 + 2), point(point) {}
};

// To go to a point.
struct UnkGotoRequest_l6aab74 : UnkNavRequest_l6aab74 {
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

    UnkGotoRequest_l6aab74() {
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
    ~UnkGotoRequest_l6aab74() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }

    // Stores the point as the target: in place when the target already holds a compatible type.
    void SetTarget(const UnkPointTarget_l6aab74& point) {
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

struct UnkPlanar_l6aab74 : CVector2D {
    explicit UnkPlanar_l6aab74(const CVector3D& v) { fn_710007b430(this, &v); }
};

inline f32 Min(f32 a, f32 b) { return a > b ? b : a; }
inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }

inline bool IsNearZero(const CVector3D& v) { return IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f) && IsNear(v.z, 0.0f); }
// Whether `a` lies within `margin` of `b`.
inline bool IsWithin(f32 a, f32 b, f32 margin) { return a - margin <= b && a + margin >= b; }

// ---- The action ----

enum { kMoving = 1, kStanding = 2, kTurning = 3 };

inline UnkActor* Owner(CShakernautChaseTargetAction* self) { return reinterpret_cast<UnkActor*>(self->entity); }
inline UnkChaseAI_l6aab74* OwnerAI(UnkActor* owner) {
    return static_cast<UnkChaseAI_l6aab74*>(owner->field_0x240);
}

// Changes what the owner does, and tells its AI.
inline void SetState(CShakernautChaseTargetAction* self, s32 state) {
    if (self->state == state)
        return;
    self->state_time = 0.0f;
    self->state = state;
    if (UnkActor* owner = Owner(self))
        if (UnkChaseAI_l6aab74* ai = OwnerAI(owner))
            ai->action_state = state;
}

// Takes the distances to keep to the target from the action, the chase's definition and the range.
inline void UpdateRange(CShakernautChaseTargetAction* self, UnkChaseAI_l6aab74* ai, UnkRange_l6aab74* range) {
    UnkActor* owner = Owner(self);
    if (!owner || !owner->field_0x240)
        return;
    UnkChaseDef_l6aab74* chase = OwnerAI(owner)->chase;
    if (!chase)
        return;
    u32 kind = ai->range_kind;
    self->reached_distance = chase->reached_distance;
    f32 min = 0.0f;
    f32 max = 0.0f;
    if (self->fMinDist != -1.0f && self->fMaxDist != -1.0f) {
        min = self->fMinDist;
        max = self->fMaxDist;
    } else {
        chase->vf_0x90(owner, &min, &max);
    }
    self->min_distance = min;
    self->max_distance = max;
    if (!range)
        return;
    range->vf_0xb8(kind, &self->min_distance, &self->max_distance);
    if (self->min_distance < 0.0f && self->max_distance < 0.0f) {
        self->min_distance = min;
        self->max_distance = max;
    }
}

inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// How far apart two bodies' middles are when they touch.
inline f32 TouchDistance(f32 width, f32 other_width) { return width * 0.5f + other_width * 0.5f; }

// The owner's movement, when it is a character's.
inline UnkMovement_l6aab74* CharacterMovement(UnkActor* owner) {
    UnkMovement_l6aab74* movement = static_cast<UnkMovement_l6aab74*>(owner->field_0x1f0);
    return movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100975b3c()) ? movement : nullptr;
}

// The direction the owner looks in, or none.
inline void GetViewDir(const UnkMovement_l6aab74* movement, Vector3& out) {
    if (movement)
        out = movement->view_dir;
    else
        out = Vector3(0.0f, 0.0f, 0.0f);
}

u32 fn_71006aab74(CShakernautChaseTargetAction* self, f32 dt) {
    self->state_time += dt;
    UnkActor* owner = Owner(self);
    if (!owner)
        return 2;

    UnkChaseAI_l6aab74* ai = OwnerAI(owner);
    UnkNavigation* navigation = ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai)) : nullptr;
    UnkChaseDef_l6aab74* chase = ai ? ai->chase : nullptr;
    UnkAnimationComponent* animation =
        Owner(self) ? static_cast<UnkAnimationComponent*>(Owner(self)->field_0x220) : nullptr;
    UnkAttacks_l6aab74* attacks =
        Owner(self) ? reinterpret_cast<UnkAttacks_l6aab74*>(Owner(self)->field_0x278) : nullptr;
    UnkMovement_l6aab74* movement =
        Owner(self) ? static_cast<UnkMovement_l6aab74*>(Owner(self)->field_0x1f0) : nullptr;
    UnkActor* target = Owner(self) ? fn_7100d7c990(Owner(self)) : nullptr;
    UnkRange_l6aab74* range = attacks ? attacks->current : nullptr;
    if (!range)
        range = ai ? ai->range : nullptr;
    if (!ai || !chase || !target)
        return 2;

    f32 owner_x = Owner(self)->field_0x44;
    f32 target_x = target->field_0x44;
    if (fn_710117b348(animation, fn_7100d2b3a8()))
        SetState(self, kTurning);
    else if (self->state == kTurning)
        SetState(self, kStanding);
    UpdateRange(self, ai, range);

    // The distance to keep: the middle of the range when the target can be reached and nothing gives one.
    bool reachable = true;
    if (!self->bIgnoreTargetAccesible && !ai->field_0x3f) {
        UnkMovement_l6aab74* target_movement = static_cast<UnkMovement_l6aab74*>(target->field_0x1f0);
        reachable = false;
        if (target_movement && target_movement->field_0xf9) {
            UnkMovement_l6aab74* own = CharacterMovement(Owner(self));
            UnkShape_l6aab74* own_shape = own ? own->GetShape() : nullptr;
            UnkMovement_l6aab74* other = reinterpret_cast<UnkMovement_l6aab74*>(target->field_0x200);
            UnkShape_l6aab74* other_shape = other ? other->GetShape() : nullptr;
            f32 radius = 0.0f;
            if (own_shape && other_shape)
                radius = TouchDistance(own_shape->GetBounds().Width(), other_shape->GetBounds().Width());
            f32 farthest = 3.4028234663852886e38f;
            UnkShakernautArea_b65a4* area = reinterpret_cast<UnkShakernautArea_b65a4*>(ai->area);
            UnkPlanar_l6aab74 at(Position(target));
            reachable = fn_71001176e8(area, &at, reinterpret_cast<u32*>(&farthest), nullptr, 0, radius);
        }
    }
    f32 desired;
    if (range)
        desired = range->GetDistance();
    else if (self->fCenterDistance != -1.0f)
        desired = self->fCenterDistance;
    else
        desired = chase->vf_0x98(Owner(self));
    if (desired <= 0.0f && reachable) {
        f32 min = self->min_distance;
        f32 max = self->max_distance;
        if (min >= 0.0f) {
            if (max >= 0.0f)
                desired = min + (max - min) * 0.5f;
            else
                desired = min + Owner(self)->field_0x37c;
        } else {
            f32 radius = Owner(self)->field_0x37c;
            if (max >= 0.0f)
                desired = max - radius;
        }
    }

    // The goal: that far from the target, on the owner's side, inside the owner's limits.
    CVector3D place = Position(target);
    CVector3D side = {place.x - Owner(self)->field_0x44 > 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f};
    CVector3D goal = place - side * desired;
    goal.y = place.y;
    f32 limit_a = 0.0f;
    f32 limit_b = 0.0f;
    if (ai->GetLimits(&limit_a, &limit_b)) {
        goal.x = goal.x <= Min(limit_a, limit_b)
                     ? Min(limit_a, limit_b)
                     : (goal.x >= Max(limit_a, limit_b) ? Max(limit_a, limit_b) : goal.x);
    }

    CVector3D look = Normalized(CVector3D{target->field_0x44 - fn_71011008a8(ai, 0).x, 0.0f, 0.0f});
    CVector3D target_place = Position(target);
    CVector3D owner_place = Position(Owner(self));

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

    Vector3 view = reinterpret_cast<const Vector3&>(look);
    f32 distance = fabsf(target_place.x - owner_place.x);
    CVector3D move = {0.0f, 0.0f, 0.0f};
    f32 speed = 0.0f;
    for (;;) {
        if (self->state == kStanding) {
            bool leave;
            if (reachable) {
                f32 x = Owner(self)->field_0x44;
                if ((before_start && IsWithin(fabsf(path_start - x), 0.0f, 1.0f)) ||
                    (after_end && IsWithin(fabsf(path_end - x), 0.0f, 1.0f)))
                    leave = false;
                else
                    leave = fabsf(goal.x - x) > self->reached_distance ||
                            (self->bGotoMovingIfNotInFrustum && fabsf(desired - distance) > self->reached_distance &&
                             ai->field_0x14f4 == 0.0f);
            } else {
                leave = !IsWithin(target->field_0x54, Owner(self)->field_0x54, 100.0f) ||
                        distance > self->reached_distance * 2.0f;
            }
            if (leave) {
                SetState(self, kMoving);
                continue;
            }
        } else if (self->state == kMoving) {
            f32 min;
            f32 max;
            if (range) {
                min = self->min_distance;
                max = self->max_distance;
            } else {
                max = desired + self->reached_distance;
                min = desired - self->reached_distance;
            }
            f32 margin = self->fMovingToIdleLimitsOffset;
            if (max >= 0.0f && min >= 0.0f && margin > 0.0f) {
                f32 span = max - min;
                if (span < margin * 3.0f)
                    margin = span * 0.33f;
            }

            speed = 1.0f;
            f32 x = Owner(self)->field_0x44;
            if ((before_start && IsWithin(fabsf(path_start - x), 0.0f, 1.0f)) ||
                (after_end && IsWithin(fabsf(path_end - x), 0.0f, 1.0f)) ||
                fabsf(goal.x - x) <= self->reached_distance) {
                SetState(self, kStanding);
            } else {
                f32 reached = self->reached_distance;
                if ((desired > 0.0f && distance - reached > desired) || (max >= 0.0f && distance > max - margin)) {
                    move = look;
                } else {
                    move = -look;
                    if (!((desired > 0.0f && distance + reached < desired) ||
                          (min >= 0.0f && distance < min + margin))) {
                        move = CVector3D{0.0f, 0.0f, 0.0f};
                        SetState(self, kStanding);
                    }
                }
            }

            speed = 1.0f;

            // The target is about to jump over the owner: wait for it.
            if (self->bAllowTargetToJumpOver && ((look.x > 0.0f && goal.x < Owner(self)->field_0x44) ||
                                                 (look.x < 0.0f && goal.x > Owner(self)->field_0x44))) {
                UnkMovement_l6aab74* other = static_cast<UnkMovement_l6aab74*>(target->field_0x1f0);
                if (other && other->field_0xf9 &&
                    ((look.x > 0.0f && other->speed_x < 0.0f) || (look.x < 0.0f && other->speed_x > 0.0f))) {
                    UnkAnimationComponent* other_animation = static_cast<UnkAnimationComponent*>(target->field_0x220);
                    if (!(other_animation && fn_710117b348(other_animation, fn_7100c372f8())) &&
                        !(target->field_0x200 &&
                          reinterpret_cast<UnkMovement_l6aab74*>(target->field_0x200)->vf_0x3b0())) {
                        f32 gap = fabsf(owner_x - target_x);
                        speed = 0.0f;
                        if (gap >= self->min_distance && gap <= self->max_distance)
                            SetState(self, kStanding);
                    }
                }
            }
        } else if (self->state == kTurning) {
            speed = 1.0f;
        }
        break;
    }

    if (self->state == kStanding && self->bIgnoreNextAttackTimeOnIdle)
        fn_7101105e24(reinterpret_cast<UnkGuiComponent_b0143*>(ai), true, &g_unk_7172705e78);
    else
        fn_7101105e24(reinterpret_cast<UnkGuiComponent_b0143*>(ai), false, &g_unk_7172705e78);

    // Without a direction to look in, or with nothing to do, the owner keeps the one it has.
    if (IsNearZero(look))
        GetViewDir(movement, view);
    if (self->bMaintainViewDirOnReached && !reachable &&IsNearZero(move) && IsNear(speed, 0.0f))
        GetViewDir(movement, view);
    if (!navigation)
        return 2;

    if (self->state == kStanding) {
        UnkStandRequest_l6aab74 request;
        request.SetSpeed(0.0f);
        request.SetDir(view);
        fn_71006f4b0c(navigation, &request, 1);
    } else {
        UnkGotoRequest_l6aab74 request;
        request.SetSpeed(speed);
        request.SetDir(view);
        request.SetTarget(UnkPointTarget_l6aab74(goal));
        request.field_0x3d = false;
        request.field_0x3e = true;
        fn_71006f4b0c(navigation, &request, 1);
    }
    self->speed_factor = speed;
    reinterpret_cast<Vector3&>(self->view_dir) = view;
    self->goal = goal;
    return 2;
}
