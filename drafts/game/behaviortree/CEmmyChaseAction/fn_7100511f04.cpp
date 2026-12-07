// CEmmyChaseAction unit. fn_7100511f04: switches the chase between its two states (0 and 1). When the
// switch is not forced it first checks that nothing blocks it (the animation's hashes, the EMMY AI's
// state, the time spent in the state). The switch stores the state in the blackboard, restarts the
// animation layer, sends the matching action to the owner's animation and hands the movement a
// direction parameter block. It finishes with the timers and fn_7100513898. Names and layouts are
// placeholders.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTypedValue.h"
#include "game/UnkTU1730.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "../../../game_s2/UnkSpitSend.h"
#include "reflected/CCharClassEmmyMaintainChaseReachableTrack.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern UnkPropertyName g_unk_71726debe0;
extern u32 g_unk_7101649db8;

struct UnkEmmyAI_l511f04 {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x27720 - 0x1350];
    u8 field_0x27720;
    u8 pad_0x27721[0x29ecc - 0x27721];
    u32 field_0x29ecc;
    u8 pad_0x29ed0[4];
    u32 field_0x29ed4;
    u8 pad_0x29ed8[0x29ef0 - 0x29ed8];
    u32 field_0x29ef0;
};

struct UnkEmmyChaseOwner_l511f04 {
    u8 pad_0x0[0x38];
    u8 field_0x38[0xc];
    u8 pad_0x44[0x218 - 0x44];
    void* field_0x218;
    UnkAnimationComponent* field_0x220;
    u8 pad_0x228[0x240 - 0x228];
    ReflectedObject* ai;  // 0x240
};

struct UnkEmmyChaseAction_l512b94 {
    u8 pad_0x0[0x18];
    UnkEmmyChaseOwner_l511f04* owner;  // 0x18
    u8 pad_0x20[0x30 - 0x20];
    u32 state;      // 0x30
    f32 time_0;     // 0x34
    f32 time_1;     // 0x38
    u32 field_0x3c;
};

// The effect block handed to the movement (vtable g_unk_7101a24db8, kind 1).
template <class T>
struct UnkOpt_l511f04 {
    T value;
    bool has;
};

struct UnkDirParams_l511f04 {
    void** vtable;
    UnkOpt_l511f04<u32> field_0x8;
    UnkOpt_l511f04<f32> field_0x10;
    UnkOpt_l511f04<f32> field_0x18[3];
    UnkOpt_l511f04<f32> field_0x28[3];
    u32 kind;  // 0x38
};

bool fn_71005540d8(UnkEmmyAI_l511f04* ai);
bool fn_7100551548(UnkEmmyAI_l511f04* ai);
void fn_7100513898(UnkEmmyChaseAction_l512b94* self, bool b, f32 time);
void fn_7100511f04(UnkEmmyChaseAction_l512b94* self, u32 a, bool b, f32 time);

static inline UnkEmmyAI_l511f04* EmmyAI(UnkEmmyChaseOwner_l511f04* owner) {
    ReflectedObject* ai = owner->ai;
    if (ai)
        ai = fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()) ? ai : nullptr;
    return reinterpret_cast<UnkEmmyAI_l511f04*>(ai);
}

static inline void SendHash(UnkAnimationComponent* anim, u64 hash) {
    UnkSpitSend(anim, hash, 0xf4061ff25a2163d6);
}

static inline bool HasAnyHash(UnkAnimationComponent* anim) {
    return fn_710117ae38(anim, 0x51c5eb289ea8ee2e, true) || fn_710117ae38(anim, 0x7bf6fde1ddb95b8b, true) ||
           fn_710117ae38(anim, 0xa627ff936ce829a5, true) || fn_710117ae38(anim, 0x641c5e36ddd0abd8, true);
}

void fn_7100511f04(UnkEmmyChaseAction_l512b94* self, u32 a, bool b, f32 time) {
    u32 old_mode = self->field_0x3c;
    UnkEmmyAI_l511f04* ai = EmmyAI(self->owner);
    UnkEmmyChaseOwner_l511f04* owner = self->owner;
    u32 start_a = ai->field_0x29ecc;
    u32 start_b = ai->field_0x29ed4;
    self->field_0x3c = ai->field_0x29ef0;
    UnkAnimationComponent* anim = owner->field_0x220;
    u32 prev;
    bool go = b;
    if (!b) {
        go = false;
        if (!(owner && anim && HasAnyHash(anim))) {
            if (!fn_7100551548(ai) && !fn_71010cab0c(owner->field_0x218)) {
                if (self->state == 1) {
                    if (!fn_710117b348(owner->field_0x220, CCharClassEmmyMaintainChaseReachableTrack::refl_GetClass()))
                        go = self->state != a;
                } else if (self->state == 0 && self->time_0 < 0.75f) {
                } else {
                    go = self->state != a;
                }
                if (!go && self->state == a)
                    go = start_b != start_a || old_mode != self->field_0x3c;
            }
        }
    }
    if (go) {
        prev = self->state;
        self->state = a;
        s32 mode = a;
        if (CBlackboard::CSection* section = fn_71010472e0(&ai->blackboard, g_unk_71726b7cb8)) {
            if (!ai->blackboard.field_0xe8) {
                UnkTypedValue v;
                v.type = base::reflection::ValueType<s32>();
                v.value = &mode;
                fn_7100332c80(section, &g_unk_71726debe0, &v);
            }
        }
        fn_7101178e08(reinterpret_cast<UnkActorTarget*>(anim), 10, false, false, -1.0f);
        if (self->state == 1 && ai->field_0x29ef0 == 1)
            fn_710117662c(reinterpret_cast<UnkActorTarget*>(anim), 10, g_unk_7101649db8 + 2, true, true, -1.0f);
        if (fn_71010cc3a4(self->owner->field_0x218) != 4 && !ai->field_0x27720 && ai->field_0x29ef0 == 1) {
            bool reachable = fn_71005540d8(ai);
            bool send = true;
            if (prev == 0 && self->state == 0) {
                if (reachable)
                    SendHash(anim, 0x7bf6fde1ddb95b8b);
                else {
                    SendHash(anim, 0x51c5eb289ea8ee2e);
                    send = false;
                }
            } else if (prev != 1 && self->state == 1) {
                if (reachable)
                    SendHash(anim, 0x641c5e36ddd0abd8);
                else {
                    SendHash(anim, 0xa627ff936ce829a5);
                    send = false;
                }
            } else if (!reachable) {
                send = false;
            }
            if (send) {
                UnkDirParams_l511f04 params;
                params.field_0x8.has = false;
                params.field_0x10.has = false;
                params.vtable = g_unk_7101a24db8 + 2;
                params.kind = 1;
                const base::math::Matrix44& m1 = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
                params.field_0x28[0].value = -m1.m[2];
                params.field_0x28[1].value = -m1.m[6];
                params.field_0x28[2].value = -m1.m[10];
                params.field_0x28[0].has = true;
                const base::math::Matrix44& m2 = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
                params.field_0x18[0].value = -m2.m[2];
                params.field_0x18[1].value = -m2.m[6];
                params.field_0x18[2].value = -m2.m[10];
                params.field_0x18[0].has = true;
                fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->owner->field_0x218), &params, 0);
            }
        }
    }
    UnkEmmyChaseOwner_l511f04* o = self->owner;
    if (o && o->field_0x220 && HasAnyHash(o->field_0x220)) {
        self->time_0 = 0;
        self->time_1 = 0;
    } else if (self->state == 1) {
        self->time_1 += time;
        self->time_0 = 0;
    } else if (self->state == 0) {
        self->time_0 += time;
        self->time_1 = 0;
    }
    fn_7100513898(self, b, time);
}
