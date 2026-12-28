// behaviortree::CChaseTargetAction's unit (tools/tu_map.py, unit 471): the update. Follows the turn animation with
// its state, finds the place to stand at beside the target, moves between idle and moving by how far the owner is
// from it, and hands the navigation where to go and where to look.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttackComponent.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "reflected/CCharClassImpactedTrack.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;

extern void* g_unk_7101a25b60[];
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726b5378;

struct UnkGuiComponent_b0143;
void fn_7101105e24(UnkGuiComponent_b0143* self, bool add, base::global::CStrId* key);

struct UnkChaseAction_ovb0132;
struct UnkChaseSizeFilter_ovb0132;
struct UnkChaseAction_l37b7b4;
struct UnkChaseHit_l37b7b4;
bool fn_710037b5c4(UnkChaseAction_ovb0132* self, void* out);
bool fn_710037b7b4(UnkChaseAction_l37b7b4* self, UnkChaseHit_l37b7b4* out);
void fn_710037bb64(UnkChaseAction_ovb0132* self, CVector3D* a, f32* b, CVector3D* c);
bool fn_710037a680(UnkChaseAction_ovb0132* self, UnkChaseSizeFilter_ovb0132* filter, u32 arg);

// What the owner does (the action's state).
enum : s32 {
    kChaseMoving = 1,
    kChaseIdle = 2,
    kChaseTurning = 3,
};

// The attack on the way: the distance it wants to the target.
struct UnkChaseAttack_l37a7e4 {
    void** vtable;
    f32 GetDistance(UnkActor* owner) {
        return reinterpret_cast<f32 (*)(UnkChaseAttack_l37a7e4*, UnkActor*)>(vtable[0xd8 / 8])(this, owner);
    }
};

// The AI component's definition: the distance to keep without an attack.
struct UnkChaseDefinition_l37a7e4 {
    void** vtable;
    f32 GetDistance(UnkActor* owner) {
        return reinterpret_cast<f32 (*)(UnkChaseDefinition_l37a7e4*, UnkActor*)>(vtable[0x98 / 8])(this, owner);
    }
};

struct UnkChaseAI_l37a7e4 {
    void** vtable;
    u8 pad_0x8[0x1140 - 0x8];
    u32 field_0x1140;
    u8 pad_0x1144[4];
    UnkChaseAttack_l37a7e4* attack;  // 0x1148
    u8 pad_0x1150[0x14f4 - 0x1150];
    f32 field_0x14f4;
    u8 pad_0x14f8[0x1610 - 0x14f8];
    UnkChaseDefinition_l37a7e4* definition;  // 0x1610
    u8 pad_0x1618[0x14518 - 0x1618];
    s32 chase_state;  // 0x14518
    u8 pad_0x1451c[0x1468c - 0x1451c];
    f32 random_center;  // 0x1468c

    // The ends of the stretch the owner may stand on.
    bool GetLimits(f32* a, f32* b) {
        return reinterpret_cast<bool (*)(UnkChaseAI_l37a7e4*, f32*, f32*)>(vtable[0x5e0 / 8])(this, a, b);
    }
};
static_assert(__builtin_offsetof(UnkChaseAI_l37a7e4, random_center) == 0x1468c, "layout");

// The movement component (+0x1f0 of an actor).
struct UnkChaseMovement_l37a7e4 {
    u8 pad_0x0[0x58];
    Vector3 dir;  // 0x58
    u8 pad_0x64[0xf9 - 0x64];
    bool field_0xf9;
    u8 pad_0xfa[0x10c - 0xfa];
    f32 speed_x;  // 0x10c
};

// The target's +0x200 component.
struct UnkChaseTargetMovement_l37a7e4 {
    void** vtable;
    bool vf_0x3b0() {
        return reinterpret_cast<bool (*)(UnkChaseTargetMovement_l37a7e4*)>(vtable[0x3b0 / 8])(this);
    }
};

static inline Vector3 Position(UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline Vector3 operator-(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

struct UnkChaseAction_l37a7e4 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x2c - 0x20];
    f32 speed_factor;  // 0x2c
    Vector3 view_dir;  // 0x30
    Vector3 goal;      // 0x3c
    bool bMaintainViewDirOnReached;  // 0x48
    u8 pad_0x49[0x51 - 0x49];
    bool bGotoMovingIfNotInFrustum;  // 0x51
    bool bAllowTargetToJumpOver;     // 0x52
    f32 fMovingToIdleLimitsOffset;   // 0x54
    bool bIgnoreNextAttackTimeOnIdle;  // 0x58
    bool bFaceObstacleFreeTargetSide;  // 0x59
    bool bUseRandomCenter;             // 0x5a
    f32 state_time;        // 0x5c
    s32 state;             // 0x60
    f32 reached_distance;  // 0x64
    f32 min_distance;      // 0x68
    f32 max_distance;      // 0x6c
    bool target_accessible;  // 0x70
    u8 pad_0x71[7];
    u8 obstacle_hit[0x48];  // 0x78
    Vector3 chase_offset;    // 0xc0
    f32 min_free_distance;   // 0xcc
    Vector3 chase_point;     // 0xd0

    void SetState(s32 next) {
        if (owner) {
            if (UnkChaseAI_l37a7e4* ai = static_cast<UnkChaseAI_l37a7e4*>(owner->field_0x240)) {
                ai->chase_state = next;
                if (next == kChaseIdle && bUseRandomCenter && state != kChaseIdle)
                    fn_71010fa828(reinterpret_cast<UnkAIComponent*>(ai));
            }
        }
        state_time = 0.0f;
        state = next;
    }

    // Which side the target is on, along x.
    Vector3 GetTargetSide() {
        Vector3 side(0.0f, 0.0f, 0.0f);
        if (owner && fn_7100d7c990(owner)) {
            f32 offset = bFaceObstacleFreeTargetSide ? chase_offset.x : (chase_point - Position(owner)).x;
            side = offset > 0.0f ? Vector3(1.0f, 0.0f, 0.0f) : Vector3(-1.0f, 0.0f, 0.0f);
        }
        return side;
    }

    // How far from the chase point to stand: what the attack on the way or else the definition asks for, or a
    // place between the least and the greatest distance when that is nothing.
    f32 GetChaseDistance();
};
static_assert(__builtin_offsetof(UnkChaseAction_l37a7e4, obstacle_hit) == 0x78, "layout");
static_assert(__builtin_offsetof(UnkChaseAction_l37a7e4, chase_point) == 0xd0, "layout");

// The attack the owner runs, else the one its AI component holds.
static inline UnkChaseAttack_l37a7e4* GetAttack(UnkAttackComponent* component, UnkChaseAI_l37a7e4* ai) {
    UnkChaseAttack_l37a7e4* attack =
        component ? static_cast<UnkChaseAttack_l37a7e4*>(component->field_0x1a0) : nullptr;
    if (!attack && ai)
        attack = ai->attack;
    return attack;
}

inline f32 UnkChaseAction_l37a7e4::GetChaseDistance() {
    UnkActor* actor = owner;
    UnkChaseAI_l37a7e4* ai = static_cast<UnkChaseAI_l37a7e4*>(actor->field_0x240);
    UnkChaseDefinition_l37a7e4* definition = ai ? ai->definition : nullptr;
    UnkChaseAttack_l37a7e4* attack = GetAttack(actor->field_0x278, ai);
    f32 distance = attack ? attack->GetDistance(actor) : definition->GetDistance(actor);
    if (distance <= 0.0f && target_accessible) {
        f32 min = min_distance;
        f32 max = max_distance;
        if (min >= 0.0f) {
            if (max >= 0.0f)
                distance = bUseRandomCenter ? ai->random_center : min + (max - min) * 0.5f;
            else
                distance = min + owner->field_0x37c;
        } else {
            f32 nearer = max - owner->field_0x37c;
            if (max >= 0.0f)
                distance = nearer;
        }
    }
    return distance;
}

// An optional vector and an optional number of a navigation request.
struct UnkChaseRequestVector_l37a7e4 {
    Vector3 value;
    bool set;

    void Set(const Vector3& v) {
        value = v;
        set = true;
    }
};

struct UnkChaseRequestNumber_l37a7e4 {
    f32 value;
    bool set;

    void Set(f32 v) {
        value = v;
        set = true;
    }
};

// What every request holds: where to look, how fast to go and what to call back.
struct UnkChaseRequest_l37a7e4 {
    void** vtable;
    UnkChaseRequestVector_l37a7e4 direction;  // 0x8
    UnkChaseRequestNumber_l37a7e4 speed;      // 0x18
    void* context;     // 0x20
    void* callback;    // 0x28
    bool has_callback;  // 0x30
    u32 kind;           // 0x34
};

// Kind 5: stand.
struct UnkChaseStandRequest_l37a7e4 : UnkChaseRequest_l37a7e4 {
    bool field_0x38;
    bool has_0x38;
    bool field_0x3a;
    bool has_0x3a;
    bool field_0x3c;
    bool has_0x3c;

    UnkChaseStandRequest_l37a7e4() {
        speed.set = false;
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b10 + 2;
        has_0x38 = false;
        has_0x3a = false;
        has_0x3c = false;
        kind = 5;
    }
};

// The point handed to the navigation (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkChasePointTarget_l37a7e4 {
    void** vtable;
    Vector3 point;
};

// Kind 1: go to a point.
struct UnkChaseGotoRequest_l37a7e4 : UnkChaseRequest_l37a7e4 {
    f32 field_0x38;
    bool has_0x38;
    bool field_0x3d;
    bool has_0x3d;
    bool field_0x3f;
    bool has_0x3f;  // 0x40
    u8 pad_0x41[7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0x68 - 0x59];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[5];
    base::reflection::UnkReflValue target;  // 0x70
    bool has_target;                        // 0x88

    UnkChaseGotoRequest_l37a7e4() {
        speed.set = false;
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        has_0x38 = false;
        has_0x3d = false;
        has_0x3f = false;
        field_0x68 = false;
        field_0x6a = false;
        target = base::reflection::refl_EmptyValue();
        field_0x58 = false;
        has_target = false;
        kind = 1;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
    }
    ~UnkChaseGotoRequest_l37a7e4() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }

    // Stores the point as the target: in place when the target already holds a compatible type.
    void SetTarget(const CType* type, const void* object) {
        const CType* current = target.type;
        if (current && target.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&target, type, object);
        } else {
            fn_71000a1c60(&target);
            fn_71000a18d4(&target, type, object, false);
        }
    }
};
static_assert(__builtin_offsetof(UnkChaseGotoRequest_l37a7e4, target) == 0x70, "layout");
static_assert(__builtin_offsetof(UnkChaseGotoRequest_l37a7e4, has_target) == 0x88, "layout");

inline bool IsNearZero(f32 value, f32 margin) {
    return value - margin <= 0.0f && value + margin >= 0.0f;
}

inline bool IsNearZero(const CVector3D& v) {
    return IsNearZero(v.x, 0.001f) && IsNearZero(v.y, 0.001f) && IsNearZero(v.z, 0.001f);
}

// The value kept between two limits given in either order.
inline f32 Clamp(const f32& value, const f32& a, const f32& b) {
    f32 low = a > b ? b : a;
    if (value <= low)
        return low;
    f32 high = a > b ? a : b;
    return value >= high ? high : value;
}

// Whether the target is being knocked back.
static inline bool IsImpacted(UnkActor* target) {
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(target->field_0x220);
    if (animation && fn_710117b348(animation, CCharClassImpactedTrack::refl_GetClass()))
        return true;
    UnkChaseTargetMovement_l37a7e4* movement =
        reinterpret_cast<UnkChaseTargetMovement_l37a7e4*>(target->field_0x200);
    return movement && movement->vf_0x3b0();
}

// Has the owner look the way it already does.
inline void KeepLooking(const UnkChaseMovement_l37a7e4* movement, Vector3& look) {
    if (movement)
        look = movement->dir;
    else
        look = Vector3(0.0f, 0.0f, 0.0f);
}

u32 fn_710037a7e4(UnkChaseAction_l37a7e4* self, f32 dt) {
    self->state_time += dt;
    UnkActor* owner = self->owner;
    if (!owner)
        return 2;
    UnkChaseAI_l37a7e4* ai = static_cast<UnkChaseAI_l37a7e4*>(owner->field_0x240);
    UnkNavigation* navigation = ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai)) : nullptr;
    UnkChaseDefinition_l37a7e4* definition = ai ? ai->definition : nullptr;
    owner = self->owner;
    UnkAnimationComponent* animation = owner ? static_cast<UnkAnimationComponent*>(owner->field_0x220) : nullptr;
    UnkAttackComponent* attacks = owner ? owner->field_0x278 : nullptr;
    UnkChaseMovement_l37a7e4* movement =
        owner ? static_cast<UnkChaseMovement_l37a7e4*>(owner->field_0x1f0) : nullptr;
    UnkActor* target = owner ? fn_7100d7c990(owner) : nullptr;
    UnkChaseAttack_l37a7e4* attack = GetAttack(attacks, ai);
    if (!ai || !definition || !target)
        return 2;

    f32 old_chase_x = self->chase_point.x;
    f32 old_owner_x = self->owner->field_0x44;
    if (fn_710117b348(animation, fn_7100d2b3a8())) {
        if (self->state != kChaseTurning)
            self->SetState(kChaseTurning);
    } else if (self->state == kChaseTurning) {
        self->SetState(kChaseIdle);
    }

    UnkChaseAction_ovb0132* action = reinterpret_cast<UnkChaseAction_ovb0132*>(self);
    fn_710037b5c4(action, &self->target_accessible);
    if (self->bFaceObstacleFreeTargetSide) {
        fn_710037b7b4(reinterpret_cast<UnkChaseAction_l37b7b4*>(self),
                      reinterpret_cast<UnkChaseHit_l37b7b4*>(self->obstacle_hit));
        fn_710037bb64(action, reinterpret_cast<CVector3D*>(&self->chase_offset), &self->min_free_distance,
                      reinterpret_cast<CVector3D*>(&self->chase_point));
    } else {
        UnkActor* chased = fn_7100d7c990(self->owner) ? fn_7100d7c990(self->owner) : self->owner;
        f32 x = chased->field_0x44;
        f32 y = chased->field_0x54;
        f32 z = chased->field_0x64;
        self->chase_point.x = x;
        self->chase_point.y = y;
        self->chase_point.z = z;
    }
    Vector3 side = self->GetTargetSide();
    fn_710037a680(action, reinterpret_cast<UnkChaseSizeFilter_ovb0132*>(attack), ai->field_0x1140);

    // The place to stand, kept on the stretch the owner may stand on.
    f32 distance = self->GetChaseDistance();
    Vector3 goal = self->chase_point - distance * side;
    goal.y = self->chase_point.y;
    f32 limit_a = 0.0f;
    f32 limit_b = 0.0f;
    if (ai->GetLimits(&limit_a, &limit_b))
        goal.x = Clamp(goal.x, limit_a, limit_b);

    CVector3D to_target;
    {
        UnkSluggerPos position = fn_71011008a8(ai, 0);
        to_target = CVector3D{self->chase_point.x - position.x, 0.0f, 0.0f};
    }
    CVector3D dir = base::math::Normalized(to_target);
    f32 owner_x = self->owner->field_0x44;
    f32 chase_distance = fabsf(self->chase_point.x - owner_x);

    // Whether the place lies past an end of the owner's path.
    f32 path_start = 0.0f;
    f32 path_end = 0.0f;
    bool before_start = false;
    bool after_end = false;
    if (CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &path_start) &&
        fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &path_end)) {
        before_start = goal.x < path_start;
        if (goal.x > path_end)
            after_end = true;
    }

    Vector3 look(dir.x, dir.y, dir.z);
    CVector3D move{0.0f, 0.0f, 0.0f};
    f32 speed = 1.0f;
    while (self->state == kChaseIdle) {
        bool leave;
        if (self->target_accessible) {
            f32 x = self->owner->field_0x44;
            if ((before_start && IsNearZero(fabsf(path_start - x), 1.0f)) ||
                (after_end && IsNearZero(fabsf(path_end - x), 1.0f)))
                leave = false;
            else if (fabsf(goal.x - x) > self->reached_distance)
                leave = true;
            else
                leave = self->bGotoMovingIfNotInFrustum &&
                        fabsf(distance - chase_distance) > self->reached_distance && ai->field_0x14f4 == 0.0f;
        } else {
            leave = chase_distance > self->reached_distance * 2.0f;
        }
        if (!leave)
            break;
        self->SetState(kChaseMoving);
    }

    if (self->state == kChaseMoving) {
        f32 min, max;
        if (attack) {
            min = self->min_distance;
            max = self->max_distance;
        } else {
            max = distance + self->reached_distance;
            min = distance - self->reached_distance;
        }
        f32 offset = self->fMovingToIdleLimitsOffset;
        if (min >= 0.0f && max >= 0.0f && offset > 0.0f) {
            f32 range = max - min;
            if (range < offset * 3.0f)
                offset = range * 0.33f;
        }
        f32 x = self->owner->field_0x44;
        if ((before_start && IsNearZero(fabsf(path_start - x), 1.0f)) ||
            (after_end && IsNearZero(fabsf(path_end - x), 1.0f)) ||
            fabsf(goal.x - x) <= self->reached_distance) {
            self->SetState(kChaseIdle);
        } else if (dir.x * side.x + dir.y * side.y + dir.z * side.z < 0.0f) {
            // Turned away from the target: wait.
        } else if ((distance > 0.0f && chase_distance - self->reached_distance > distance) ||
                   (max >= 0.0f && chase_distance > max - offset)) {
            move = dir;
        } else {
            CVector3D away = -dir;
            if ((distance > 0.0f && chase_distance + self->reached_distance < distance) ||
                (min >= 0.0f && chase_distance < min + offset))
                move = away;
            else
                self->SetState(kChaseIdle);
        }

        // Stop short of a target that jumps over the owner.
        if (self->bAllowTargetToJumpOver && ((dir.x > 0.0f && goal.x < self->owner->field_0x44) ||
                                             (dir.x < 0.0f && goal.x > self->owner->field_0x44))) {
            UnkChaseMovement_l37a7e4* jump = static_cast<UnkChaseMovement_l37a7e4*>(target->field_0x1f0);
            if (jump && jump->field_0xf9 &&
                ((dir.x > 0.0f && jump->speed_x < 0.0f) || (dir.x < 0.0f && jump->speed_x > 0.0f))) {
                if (IsImpacted(target)) {
                    speed = 1.0f;
                } else {
                    speed = 0.0f;
                    f32 old_distance = fabsf(old_owner_x - old_chase_x);
                    if (old_distance >= self->min_distance && old_distance <= self->max_distance &&
                        self->state != kChaseIdle)
                        self->SetState(kChaseIdle);
                }
            }
        }
    } else if (self->state != kChaseTurning) {
        speed = 0.0f;
    }

    if (self->state == kChaseIdle && self->bIgnoreNextAttackTimeOnIdle)
        fn_7101105e24(reinterpret_cast<UnkGuiComponent_b0143*>(ai), true, &g_unk_71726b5378);
    else
        fn_7101105e24(reinterpret_cast<UnkGuiComponent_b0143*>(ai), false, &g_unk_71726b5378);
    if (IsNearZero(dir))
        KeepLooking(movement, look);
    if (self->bMaintainViewDirOnReached && !self->target_accessible && IsNearZero(move) && IsNearZero(speed, 0.001f))
        KeepLooking(movement, look);
    if (!navigation)
        return 2;

    if (self->state == kChaseIdle) {
        UnkChaseStandRequest_l37a7e4 request;
        request.speed.Set(0.0f);
        request.direction.Set(look);
        fn_71006f4b0c(navigation, &request, 1);
        if (self->bUseRandomCenter)
            fn_71010fa828(reinterpret_cast<UnkAIComponent*>(ai));
    } else {
        UnkChaseGotoRequest_l37a7e4 request;
        request.speed.Set(speed);
        request.direction.Set(look);
        UnkChasePointTarget_l37a7e4 point;
        point.vtable = g_unk_7101a25b60 + 2;
        point.point = goal;
        request.has_target = true;
        request.SetTarget(fn_7100701c54(), &point);
        request.field_0x3d = false;
        request.has_0x3d = true;
        fn_71006f4b0c(navigation, &request, 1);
    }
    self->speed_factor = speed;
    self->view_dir = look;
    self->goal = goal;
    return 2;
}
