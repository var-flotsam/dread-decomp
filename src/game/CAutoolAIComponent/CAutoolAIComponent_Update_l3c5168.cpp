// CAutoolAIComponent's unit: the update. Slows the robot down as it nears where its navigation goes and points the
// way it leans; then runs the base update and the thrusters, and ends the wait that is over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAutoolAIComponent.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;

// CCharClassAutoolAIComponent::CTunableCharClassAutoolAIComponent
extern base::reflection::UnkTunable g_tunable_char_class_autool_ai_component;

struct UnkAutoolTunable_l3c5168 {
    u8 pad_0x0[0x30];
    f32 slow_distance;  // 0x30
    f32 min_approach;   // 0x34
    f32 turn_speed;     // 0x38
    u8 pad_0x3c[4];
    f32 near_speed;  // 0x40
    f32 far_speed;   // 0x44
};

struct UnkAutoolDistance_l3c5168 {
    u8 pad_0x0[0x10];
    f32 value;  // 0x10
    bool has;   // 0x14
};

struct UnkAutoolMovement_l3c5168 {
    u8 pad_0x0[0x40];
    f32 field_0x40;
    u8 pad_0x44[0x38];
    f32 field_0x7c;
};

UnkAutoolDistance_l3c5168* fn_71010cc3c4(UnkAutoolMovement_l3c5168* movement);

// CAIGotoPointNavigationState::STarget: gives the point to go to.
struct UnkAutoolTarget_l3c5168 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual Vector3 Position() const;
};

// The navigation's states: 1, going to a point; 2, following a path.
struct UnkAutoolNavState_l3c5168 {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
};

struct UnkAutoolGotoState_l3c5168 {
    u8 pad_0x0[0x120];
    base::reflection::UnkReflValue target;  // 0x120

    const UnkAutoolTarget_l3c5168* Target() {
        fn_710009d50c(target.type, reinterpret_cast<const CType*>(fn_71007019f0()));
        return base::reflection::refl_ArgValue<UnkAutoolTarget_l3c5168>(&target);
    }};

struct UnkAutoolNavMachine_l3c5168 {
    u8 pad_0x0[0x10];
    UnkAutoolNavState_l3c5168* current;  // 0x10
};

struct UnkAutoolNavStates_l3c5168 {
    UnkAutoolNavMachine_l3c5168* machine;    // 0x0
    UnkAutoolGotoState_l3c5168* goto_point;  // 0x8
    void* follow_path;                       // 0x10

    bool IsCurrent(u32 id) const { return machine && machine->current && machine->current->id == id; }
};

struct UnkAutoolNavigation_l3c5168 {
    u8 pad_0x0[0xb0];
    UnkAutoolNavStates_l3c5168* states;  // 0xb0
};

struct UnkAutoolInput_l3c5168 {
    u8 pad_0x0[0x70];
    f32 field_0x70;
    u8 pad_0x74[8];
    f32 field_0x7c;
};

struct UnkAutoolOwner_l3c5168 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x188];
    UnkAutoolInput_l3c5168* input;  // 0x1f0
    u8 pad_0x1f8[0x20];
    UnkAutoolMovement_l3c5168* movement;  // 0x218
    u8 pad_0x220[0x78];
    UnkAutoolNavigation_l3c5168* navigation;  // 0x298

    CVector3D Position() const { return CVector3D{x, y, z}; }
};
static_assert(__builtin_offsetof(UnkAutoolOwner_l3c5168, movement) == 0x218, "layout");
static_assert(__builtin_offsetof(UnkAutoolOwner_l3c5168, navigation) == 0x298, "layout");

struct UnkAutoolDirection_l3c5168 {
    f32 x, y, z;
};

struct UnkAutoolAI_l3c5168 {
    u8 pad_0x0[0x30];
    UnkAutoolOwner_l3c5168* owner;  // 0x30
    u8 pad_0x38[0x1473a];
    bool waiting;  // 0x14772
    u8 pad_0x14773;
    f32 wait_time;                         // 0x14774
    f32 distance;                          // 0x14778
    f32 approach;                          // 0x1477c
    f32 approach_floor;                    // 0x14780
    f32 speed;                             // 0x14784
    UnkAutoolDirection_l3c5168 direction;  // 0x14788
};
static_assert(__builtin_offsetof(UnkAutoolAI_l3c5168, waiting) == 0x14772, "layout");
static_assert(__builtin_offsetof(UnkAutoolAI_l3c5168, direction) == 0x14788, "layout");

struct UnkAutoolAI_l3c54ac;
void fn_71003c54ac(UnkAutoolAI_l3c54ac* self);

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (v >= hi ? hi : v);
}

static inline f32 Lerp(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return (1.0f - t) * a + t * b;
}

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

void fn_71003c5168(UnkAutoolAI_l3c5168* self, f32 dt) {
    UnkAutoolMovement_l3c5168* movement = self->owner->movement;
    UnkAutoolNavigation_l3c5168* navigation = self->owner->navigation;
    if (movement && navigation) {
        self->distance = 3.4028235e38f;
        UnkAutoolNavStates_l3c5168* states = navigation->states;
        if (states->IsCurrent(1) && states->goto_point) {
            Vector3 point = states->goto_point->Target()->Position();
            self->distance = Distance(reinterpret_cast<const CVector3D&>(point), self->owner->Position());
        } else if (states->IsCurrent(2) && states->follow_path) {
            UnkAutoolDistance_l3c5168* left = fn_71010cc3c4(movement);
            if (left->has)
                self->distance = left->value;
        }

        const UnkAutoolTunable_l3c5168* tunable =
            reinterpret_cast<const UnkAutoolTunable_l3c5168*>(&g_tunable_char_class_autool_ai_component);
        const f32 slow_distance = tunable->slow_distance;
        const f32 min_approach = tunable->min_approach;
        const f32 turn_speed = tunable->turn_speed;
        f32 approach = Clamp(self->distance / slow_distance, 0.0f, 1.0f);
        self->approach = approach;
        self->approach_floor = Clamp(approach, min_approach, 1.0f);
        f32 lean = Clamp((self->owner->input->field_0x7c - min_approach) / (1.0f - min_approach), 0.0f, 1.0f);
        self->speed = Lerp(tunable->near_speed, tunable->far_speed, approach);
        self->direction.x = Sign(self->owner->input->field_0x70);
        self->direction.y = 0.0f;
        self->direction.z = 0.0f;
        f32 turn = movement->field_0x40;
        if (fabsf(turn) > 0.1f && !IsNear(movement->field_0x7c, 0.0f)) {
            self->direction.y = -(turn_speed * lean);
            self->direction.x = Sign(turn);
        }
        UnkAutoolDirection_l3c5168& direction = self->direction;
        f32 inverse = 1.0f / (sqrtf(direction.x * direction.x + direction.y * direction.y +
                                    direction.z * direction.z) + 0.0001f);
        direction.x *= inverse;
        direction.y *= inverse;
        direction.z *= inverse;
    }
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    fn_71003c54ac(reinterpret_cast<UnkAutoolAI_l3c54ac*>(self));
    if (self->waiting && self->wait_time < 1.0f) {
        self->waiting = false;
        fn_71003c4e64(reinterpret_cast<UnkSelf_71003c716c*>(self), 1);
    }
}
