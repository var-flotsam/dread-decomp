// behaviortree::CScorpiusRegereratingMaskAction's unit: updates the node. It scales the tunable value
// (g_tunable_char_class_tweak_play_rate_track +0xac) with how far the mask has regenerated and, while the owner is idle, walks the
// action through its stages (+0x2c): 0 waits for the AI to allow it and turns the owner's target away,
// 1 waits for the regeneration time, 2 waits and then either sends the animation a request or tells the AI
// to go on. Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttackComponent.h"
#include "game/CCharClassScorpiusAIComponent.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/CEnemyMovement.h"
#include "game/CScorpiusAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU27.h"
#include "game/UnkTU53.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkScorpiusKey_b59a4;
extern UnkScorpiusKey_b59a4 g_unk_7172703bc0 __attribute__((visibility("hidden")));
extern UnkScorpiusKey_b59a4 g_unk_7172703bc8 __attribute__((visibility("hidden")));
extern u64 g_unk_710164a538;
extern u64 g_unk_710164a540;
void fn_710069408c(UnkScorpiusAI_b59a4* self);

struct UnkScorpiusCharClass_l68d3b8 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x590 - 0x8];
    f32 field_0x590;
    u8 pad_0x594[4];
    base::global::CStrId field_0x598;
    f32 field_0x5a0;
    f32 field_0x5a4;
};

struct UnkScorpiusAI_l68d3b8 : base::reflection::ReflectedObject {
    u8 pad_0x8[8];
    UnkScorpiusCharClass_l68d3b8* charClass;  // 0x10
};

struct UnkMaskTunable_l68d3b8 {
    u8 pad_0x0[0xac];
    f32 field_0xac;
};

struct UnkScorpiusTunable_l68d3b8 {
    u8 pad_0x0[0x38];
    f32 field_0x38;
};

struct UnkMaskOwner_l68d3b8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    void* movement;                 // 0x218
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkScorpiusAI_l68d3b8* ai;  // 0x240
    u8 pad_0x248[0x10];
    void* field_0x258;
    u8 pad_0x260[0x38];
    void* navigation;  // 0x298
    u8 pad_0x2a0[0x48];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkMaskOwner_l68d3b8, timeline) == 0x2e8, "layout");

struct UnkMaskUpdate_l68d3b8 {
    u8 pad_0x0[0x18];
    UnkMaskOwner_l68d3b8* owner;  // 0x18
    u8 pad_0x20[0xc];
    s32 stage;  // 0x2c
    f32 timer0;  // 0x30
    f32 timer1;  // 0x34
};

// The block sent to the owner's +0x298 to turn it (vtable g_unk_7101a24b58).
struct UnkMaskTurn_l68d3b8 {
    void** vtable = g_unk_7101a24b58 + 2;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
    bool has_direction = false;  // 0x14
    u8 pad_0x15[7];
    bool field_0x1c = false;
    u64 field_0x20 = 0;
    u64 field_0x28 = 0;
    bool field_0x30 = false;
    u32 field_0x34 = 0;

    void SetDirection(const base::math::Vector3& direction) {
        x = direction.x;
        y = direction.y;
        z = direction.z;
        has_direction = true;
    }
};
static_assert(sizeof(UnkMaskTurn_l68d3b8) == 0x38, "layout");

// Whether the object is of the getter's class (or derives from it).
inline bool IsA_l68d3b8(base::reflection::ReflectedObject* object, const base::reflection::CClass* (*get_class)()) {
    return fn_710009d50c(object->refl_GetDynamicClass(), get_class());
}

inline f32 AtLeastOne_l68d3b8(f32 v) {
    return !(v < 1.0f) ? v : 1.0f;
}

// Has the owner turn to face the other way.
static inline void TurnAround_l68d3b8(UnkMaskOwner_l68d3b8* owner) {
    if (!owner)
        return;
    void* navigation = owner->navigation;
    if (!navigation)
        return;
    UnkMaskTurn_l68d3b8 turn;
    const base::math::Matrix44& m = fn_710002614c(&owner->xform);
    turn.SetDirection(base::math::Vector3(-m.m[2], -m.m[6], -m.m[10]));
    fn_71006f4b0c(navigation, &turn, 0);
}

// Whether the owner's target is behind it.
static inline bool IsTargetBehind_l68d3b8(UnkMaskOwner_l68d3b8* const& owner) {
    const UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(owner));
    const UnkActor* self = reinterpret_cast<const UnkActor*>(owner);
    f32 dx = target->field_0x44 - self->field_0x44;
    f32 dy = target->field_0x54 - self->field_0x54;
    f32 dz = target->field_0x64 - self->field_0x64;
    const base::math::Matrix44& m = fn_710002614c(&owner->xform);
    return dx * m.m[2] + dy * m.m[6] + dz * m.m[10] < 0.0f;
}

static inline void SendTurn_l68d3b8(UnkAnimationComponent* animation, base::reflection::UnkReflTypeIdArg* mode,
                                    base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 1;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, 0xf9ddf18a72f51424, 0xf4061ff25a2163d6, mode,
                                          &g_action_blend_time_default, &g_anim_time_ref_start, mask);
}

u32 fn_710068d3b8(UnkMaskUpdate_l68d3b8* self, f32 dt) {
    UnkMaskTunable_l68d3b8* tunable = reinterpret_cast<UnkMaskTunable_l68d3b8*>(&g_tunable_char_class_tweak_play_rate_track);
    UnkScorpiusAI_l68d3b8* ai = self->owner->ai;
    if (ai && !IsA_l68d3b8(ai, fn_7100690c74))
        ai = nullptr;
    UnkScorpiusCharClass_l68d3b8* charClass = ai ? ai->charClass : nullptr;
    if (charClass && !IsA_l68d3b8(charClass, fn_710068f63c))
        charClass = nullptr;
    f32 speed = 1.0f;
    bool ready = false;
    if (charClass) {
        tunable->field_0xac = 1.0f;
        const f32 total = charClass->field_0x5a0 + charClass->field_0x5a4;
        f32 done = 0.0f;
        switch (self->stage) {
        case 1:
            done = self->timer1;
            break;
        case 2:
            done = charClass->field_0x5a0 + self->timer0;
            break;
        }
        if (done <= 0.0f)
            done = 0.0f;
        else if (done >= total)
            done = total;
        f32 ratio = done / total;
        if (charClass->field_0x598.data != &g_string_pool->empty)
            ratio = fn_7100076020(ratio, charClass->field_0x598.Text());
        speed = ratio * (AtLeastOne_l68d3b8(charClass->field_0x590) - 1.0f) + 1.0f;
        ready = true;
    }
    tunable->field_0xac = speed;

    void* movement = self->owner->movement;
    if (!movement || fn_71010cab0c(movement) || !ready)
        return 2;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return 2;
    switch (self->stage) {
    case 0: {
        f32 value = 0.0f;
        if (fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(self->owner->ai), &value) &&
            value <= reinterpret_cast<UnkScorpiusTunable_l68d3b8*>(&g_tunable_char_class_scorpius_ai_component)->field_0x38 &&
            fn_710069409c(reinterpret_cast<UnkScorpiusAI_b59a4*>(ai), &g_unk_7172703bc0, false, -1.0f, -1.0f)) {
            self->stage = 1;
            self->timer1 = 0.0f;
            if (UnkTimelineComponent* timeline = self->owner->timeline) {
                fn_7100a2b7b8(timeline, &g_unk_710164a538);
                u32 layers = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &g_unk_710164a540, &layers, false, -1.0f);
            }
            TurnAround_l68d3b8(self->owner);
        }
        break;
    }
    case 1:
        if (self->timer1 >= 0.0f) {
            self->timer1 += dt;
            if (self->timer1 > charClass->field_0x5a0) {
                if (fn_710117b348(animation, fn_7100c0d1d8()) || fn_7101136308(self->owner->field_0x258)) {
                    self->stage = 2;
                } else if (fn_710117b348(animation, fn_7100c4b288())) {
                    self->timer1 = -1.0f;
                    self->stage = 2;
                }
            }
        }
        break;
    case 2:
        // Declared ahead of a later label (no lifetime markers): the request keeps its own slots.
        base::reflection::UnkReflTypeIdArg mode, mask;
        f32 limit;
        self->timer0 += dt;
        limit = charClass->field_0x5a4 + 0.5f;
        fn_7101136308(self->owner->field_0x258);
        if (self->timer0 >= limit && !fn_7101136308(self->owner->field_0x258) &&
            !fn_710117b348(self->owner->animation, fn_7100c0d1d8())) {
            if (IsTargetBehind_l68d3b8(self->owner)) {
                SendTurn_l68d3b8(animation, &mode, &mask);
                self->stage = 1;
                self->timer0 = 0.0f;
                self->timer1 = 0.0f;
            } else if (fn_710069409c(reinterpret_cast<UnkScorpiusAI_b59a4*>(ai), &g_unk_7172703bc8, true, -1.0f, -1.0f)) {
                self->stage = 3;
                fn_710069408c(reinterpret_cast<UnkScorpiusAI_b59a4*>(ai));
            }
        }
        break;
    default:
        break;
    }
    return 2;
}
