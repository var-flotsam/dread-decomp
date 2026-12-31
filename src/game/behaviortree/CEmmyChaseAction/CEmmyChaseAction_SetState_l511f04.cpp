// CEmmyChaseAction unit. fn_7100511f04: switches the chase between its two states (0 and 1). When the switch is
// not forced it first checks that nothing blocks it (the animation's actions, the EMMY AI, the time spent in the
// state). The switch stores the state in the blackboard, restarts the animation layer, sends the matching action
// to the owner's animation and hands the movement its direction. It finishes with the timers and fn_7100513898.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "reflected/CCharClassEmmyMaintainChaseReachableTrack.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

extern u32 g_unk_7101649db8;

struct UnkEmmyAI_l511f04 {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x27720 - 0x1350];
    bool field_0x27720;
    u8 pad_0x27721[0x29ecc - 0x27721];
    u32 field_0x29ecc;
    u8 pad_0x29ed0[4];
    u32 field_0x29ed4;
    u8 pad_0x29ed8[0x29ef0 - 0x29ed8];
    u32 mode;  // 0x29ef0
};
static_assert(__builtin_offsetof(UnkEmmyAI_l511f04, mode) == 0x29ef0, "layout");

struct UnkEmmyChaseOwner_l511f04 {
    u8 pad_0x0[0x38];
    u8 transform[0xc];  // 0x38
    u8 pad_0x44[0x218 - 0x44];
    UnkEffectSink* movement;           // 0x218
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    ReflectedObject* ai;  // 0x240
};

struct UnkEmmyChase_l511f04 {
    u8 pad_0x0[0x18];
    UnkEmmyChaseOwner_l511f04* owner;  // 0x18
    u8 pad_0x20[0x30 - 0x20];
    u32 state;   // 0x30
    f32 time_0;  // 0x34, spent in state 0
    f32 time_1;  // 0x38, spent in state 1
    u32 mode;    // 0x3c
};

// A direction and whether it is given.
struct UnkOptDir_l511f04 {
    Vector3 value;
    bool has;

    void Clear() {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        has = false;
    }
    void Set(const Vector3& v) {
        value = v;
        has = true;
    }
};

// The block handed to the movement (game/UnkEffectParams_b0117.h, kind 1), with its directions typed.
struct UnkDirParams_l511f04 {
    void** vtable;
    u32 field_0x8;
    bool field_0xc;
    u32 field_0x10;
    bool field_0x14;
    UnkOptDir_l511f04 field_0x18;
    UnkOptDir_l511f04 field_0x28;
    u32 kind;  // 0x38
    u8 pad_0x3c;
    bool field_0x3d;
    u8 pad_0x3e;
    bool field_0x3f;
    u8 pad_0x40;
    bool field_0x41;
    f32 field_0x44[3];
    bool field_0x50;
    u8 pad_0x51;
    bool field_0x52;

    UnkDirParams_l511f04() {
        field_0xc = false;
        field_0x14 = false;
        field_0x18.Clear();
        field_0x28.Clear();
        vtable = g_unk_7101a24db8 + 2;
        field_0x3d = false;
        field_0x3f = false;
        field_0x41 = false;
        field_0x52 = false;
        field_0x44[0] = 0.0f;
        field_0x44[1] = 0.0f;
        field_0x44[2] = 0.0f;
        field_0x50 = false;
        kind = 1;
    }
};

static_assert(__builtin_offsetof(UnkDirParams_l511f04, field_0x52) == 0x52, "layout");

struct UnkPathAI_b0193;
bool fn_71005540d8(UnkPathAI_b0193* self);  // whether the target can be reached
bool fn_7100551548(UnkEmmyAI_l511f04* ai);
struct UnkEmmyChaseAction_l513898;
void fn_7100513898(UnkEmmyChaseAction_l513898* self, bool snap, f32 dt);

// Whether the owner's animation plays one of the four actions a switch sends.
static inline bool IsSwitching_l511f04(UnkEmmyChaseOwner_l511f04* owner) {
    return owner && owner->animation &&
           (fn_710117ae38(owner->animation, 0x51c528eba89eee2e, true) ||
            fn_710117ae38(owner->animation, 0x7bf6fde1ddb95b8b, true) ||
            fn_710117ae38(owner->animation, 0xa62793ffe86c29a5, true) ||
            fn_710117ae38(owner->animation, 0x641c5e36ddd0abd8, true));
}

// Whether an unforced switch may leave the current state: nothing holds it.
static inline bool MayLeave_l511f04(UnkEmmyChase_l511f04* self, UnkEmmyAI_l511f04* ai) {
    if (IsSwitching_l511f04(self->owner) || fn_7100551548(ai) || fn_71010cab0c(self->owner->movement))
        return false;
    switch (self->state) {
    case 0:
        if (!(self->time_0 >= 0.75f))
            return false;
        break;
    case 1:
        if (fn_710117b348(self->owner->animation, CCharClassEmmyMaintainChaseReachableTrack::refl_GetClass()))
            return false;
        break;
    }
    return true;
}

template <class T>
static inline void SetProperty_l511f04(CBlackboard* blackboard, UnkPropertyName* name, T* value) {
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, g_unk_71726b7cb8)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = value;
            fn_7100332c80(section, name, &v);
        }
    }
}

// The direction the owner faces away from.
static inline Vector3 Backward_l511f04(UnkEmmyChaseOwner_l511f04* owner) {
    const Matrix44& m = fn_710002614c(reinterpret_cast<const Matrix44*>(owner->transform));
    return Vector3(-m.m[2], -m.m[6], -m.m[10]);
}

void fn_7100511f04(UnkEmmyChaseAction_l512b94* action, u32 state, bool forced, f32 time) {
    UnkEmmyChase_l511f04* self = reinterpret_cast<UnkEmmyChase_l511f04*>(action);
    u32 old_mode = self->mode;
    ReflectedObject* component = self->owner->ai;
    if (component && !fn_710009d50c(component->refl_GetDynamicClass(), fn_710053b934()))
        component = nullptr;
    UnkEmmyAI_l511f04* ai = reinterpret_cast<UnkEmmyAI_l511f04*>(component);
    u32 before = ai->field_0x29ecc;
    u32 now = ai->field_0x29ed4;
    self->mode = ai->mode;
    UnkAnimationComponent* animation = self->owner->animation;
    if (forced || (MayLeave_l511f04(self, ai) &&
                   (self->state != state || old_mode != self->mode || now != before))) {
        u32 previous = self->state;
        self->state = state;
        s32 value = state;
        SetProperty_l511f04(&ai->blackboard, reinterpret_cast<UnkPropertyName*>(g_unk_71726debe0), &value);
        fn_7101178e08(reinterpret_cast<UnkActorTarget*>(animation), 10, false, false, -1.0f);
        if (self->state == 1 && ai->mode == 1)
            fn_710117662c(reinterpret_cast<UnkActorTarget*>(animation), 10, g_unk_7101649db8 + 2, true, true, -1.0f);
        if (fn_71010cc3a4(self->owner->movement) != 4 && !ai->field_0x27720 && ai->mode == 1) {
            bool reachable = fn_71005540d8(reinterpret_cast<UnkPathAI_b0193*>(ai));
            u32 current = self->state;
            if (!(previous == 0 || current != 0)) {
                if (reachable)
                    UnkSendAction(animation, 0x7bf6fde1ddb95b8b, 0xf4061ff25a2163d6, 0,
                                  base::global::timeline::AllLayers().bits);
                else
                    UnkSendAction(animation, 0x51c528eba89eee2e, 0xf4061ff25a2163d6, 0,
                                  base::global::timeline::AllLayers().bits);
            } else if (!(previous == 1 || current != 1)) {
                if (reachable)
                    UnkSendAction(animation, 0x641c5e36ddd0abd8, 0xf4061ff25a2163d6, 0,
                                  base::global::timeline::AllLayers().bits);
                else
                    UnkSendAction(animation, 0xa62793ffe86c29a5, 0xf4061ff25a2163d6, 0,
                                  base::global::timeline::AllLayers().bits);
            }
            if (reachable) {
                UnkDirParams_l511f04 params;
                params.field_0x28.Set(Backward_l511f04(self->owner));
                params.field_0x18.Set(Backward_l511f04(self->owner));
                fn_71010c7e6c(self->owner->movement, &params, 0);
            }
        }
    }

    if (IsSwitching_l511f04(self->owner)) {
        self->time_0 = 0.0f;
        self->time_1 = 0.0f;
    } else {
        switch (self->state) {
        case 0:
            self->time_0 += time;
            self->time_1 = 0.0f;
            break;
        case 1:
            self->time_0 = 0.0f;
            self->time_1 += time;
            break;
        }
    }
    fn_7100513898(reinterpret_cast<UnkEmmyChaseAction_l513898*>(self), forced, time);
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
