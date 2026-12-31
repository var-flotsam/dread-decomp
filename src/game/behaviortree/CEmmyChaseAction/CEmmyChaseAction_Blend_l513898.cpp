// behaviortree::CEmmyChaseAction unit (tools/tu_map.py unit 801): moves the chase blend towards its target
// (picked from the AI's list or the distance to the target), then lets an override-blend track drive it down
// and hands the result to the animation's property bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1134.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkEmmyAILists_b46a1;
bool fn_710055b574(UnkEmmyAILists_b46a1* self, f32* out);
bool fn_710055b5c8(UnkEmmyAILists_b46a1* self, f32* out);

const base::reflection::CClass* fn_7100c43af8();  // CCharClassOverrideBlendValueTrack::refl_GetClass

extern CStrId g_unk_71726dec08 __attribute__((visibility("hidden")));

static const u64 kBlendTrack = 0xf4061ff25a2163d6;

// The distances the chase blend is scaled between.
struct UnkEmmyChaseTunables_l513898 {
    u8 pad_0x0[0x19c];
    f32 near;  // 0x19c
    f32 far;   // 0x1a0
};

// The EMMY's character class component (CCharClassEmmyAIComponent).
struct UnkEmmyCharClass_l513898 {
    virtual const base::reflection::CClass* refl_GetDynamicClass() const;
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual UnkEmmyChaseTunables_l513898* vf_0xd8();
};

// The AI component every enemy has (CAIComponent).
struct UnkAI_l513898 : ReflectedObject {
    u8 pad_0x8[0x8];
    UnkEmmyCharClass_l513898* char_class;  // 0x10
    u64 pad_0x18[(0x146b0 - 0x18) / 8];
};
static_assert(sizeof(UnkAI_l513898) == 0x146b0, "layout");

// The EMMY's (CEmmyAIComponent).
struct UnkEmmyAI_l513898 : UnkAI_l513898 {
    u8 pad_0x146b0[0x29ecc - 0x146b0];
    s32 state;  // 0x29ecc
    u8 pad_0x29ed0[0x4];
    s32 substate;  // 0x29ed4
};
static_assert(__builtin_offsetof(UnkEmmyAI_l513898, state) == 0x29ecc, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l513898, substate) == 0x29ed4, "layout");

// The override-blend track the query finds.
struct UnkBlendTrack_l513898 {
    u8 pad_0x0[0x10];
    f32 start_time;  // 0x10
    u8 pad_0x14[0x4];
    f32 value;  // 0x18
};

struct UnkEmmyOwner_l513898 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x220 - 0x48];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkAI_l513898* ai;  // 0x240
};

// The action again, as its override is read.
struct UnkBlendOverride_l513898 {
    u8 pad_0x0[0x48];
    f32 blend;      // 0x48
    u8 pad_0x4c[0x80 - 0x4c];
    bool overridden;    // 0x80
    f32 override_rate;  // 0x84
    f32 override_end;   // 0x88
    f32 override_from;  // 0x8c
    f32 override_time;  // 0x90

    bool IsOverridden() const { return overridden; }
};

struct UnkEmmyChaseAction_l513898 {
    u8 pad_0x0[0x18];
    UnkEmmyOwner_l513898* owner;  // 0x18
    u8 pad_0x20[0x44 - 0x20];
    f32 rate;       // 0x44
    f32 blend;      // 0x48
    f32 target;     // 0x4c
    s32 direction;  // 0x50
    f32 timer;      // 0x54
    u8 pad_0x58[0x80 - 0x58];
    bool overridden;    // 0x80
    f32 override_rate;  // 0x84
    f32 override_end;   // 0x88
    f32 override_from;  // 0x8c
    f32 override_time;  // 0x90
};

static inline UnkEmmyAI_l513898* AsEmmyAI(UnkAI_l513898* ai) {
    return fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()) ? static_cast<UnkEmmyAI_l513898*>(ai) : nullptr;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100513898(UnkEmmyChaseAction_l513898* self, bool snap, f32 dt) {
    UnkAI_l513898* component = self->owner->ai;
    UnkEmmyAI_l513898* ai = component ? AsEmmyAI(component) : nullptr;
    if (!ai)
        return;
    UnkEmmyCharClass_l513898* char_class = ai->char_class;
    if (!char_class || !fn_710009d50c(char_class->refl_GetDynamicClass(), fn_710051e010()))
        return;

    f32 own_x = self->owner->x;
    f32 target_x = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner))->field_0x44;
    f32 far = char_class->vf_0xd8()->far;
    f32 near = char_class->vf_0xd8()->near;
    s32 state = ai->state;
    s32 substate = ai->substate;

    // Not chasing: the blend goes to 0. Chasing: the AI's list gives the target, or else the distance
    // to the target scaled between the tunables' two distances.
    s32 now = AsEmmyAI(self->owner->ai)->state;
    f32& target = self->target;
    bool idle = false;
    bool from_list = false;
    f32 goal = 0.0f;
    if (now == 2) {
        idle = false;
        if (fn_710055b574(reinterpret_cast<UnkEmmyAILists_b46a1*>(ai), &target)) {
            from_list = true;
        } else {
            from_list = false;
            f32 distance = __builtin_fabsf(own_x - target_x);
            if (distance <= near)
                goal = 0.0f;
            else if (distance >= far)
                goal = 1.0f;
            else
                goal = (distance - near) / (far - near);
        }
    } else {
        idle = true;
        from_list = false;
        goal = 0.0f;
    }
    if (!from_list)
        target = goal;

    if (snap) {
        self->blend = self->target;
        self->rate = 5.0f / 6.0f;
    } else {
        if (state == 1 && substate == 2)
            self->rate = 1.0f;
        else if (state == 2)
            self->rate = 5.0f / 6.0f;
        f32 rate = self->rate;
        fn_710055b5c8(reinterpret_cast<UnkEmmyAILists_b46a1*>(ai), &rate);
        f32 step = rate * dt;
        f32 blend = self->blend;
        f32 end = self->target;
        if (blend < end) {
            bool waited;
            if (!(self->direction == 1)) {
                self->direction = 1;
                self->timer = 0.0f;
                waited = false;
            } else {
                f32 time = self->timer + dt;
                waited = time >= 1.0f;
                self->timer = time;
            }
            waited = from_list || waited;
            if ((idle | waited) == true) {
                blend += step;
                self->blend = blend;
                if (blend > end)
                    self->blend = end;
            }
        } else if (blend > end) {
            bool waited;
            if (self->direction == -1) {
                f32 time = self->timer + dt;
                waited = time >= 0.0f;
                self->timer = time;
            } else {
                self->direction = -1;
                self->timer = 0.0f;
                waited = true;
            }
            waited = from_list || waited;
            if ((idle | waited) == true) {
                blend -= step;
                self->blend = blend;
                if (blend < end)
                    self->blend = end;
            }
        } else if (self->direction == 0) {
            self->timer += dt;
        } else {
            self->direction = 0;
            self->timer = 0.0f;
        }
    }

    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return;
    UnkTrackQuery query;
    query.cls = fn_7100c43af8();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(animation, &query);
    const UnkBlendOverride_l513898* override = reinterpret_cast<const UnkBlendOverride_l513898*>(self);
    f32 value;
    if (!query.result) {
        self->overridden = false;
        value = override->blend;
    } else {
        if (!self->overridden) {
            self->override_end = reinterpret_cast<UnkBlendTrack_l513898*>(query.result)->value;
            if (self->blend > self->override_end) {
                self->overridden = true;
                s32 length = fn_7101177da8(animation, kBlendTrack);
                f32 start = reinterpret_cast<UnkBlendTrack_l513898*>(query.result)->start_time;
                f32 from = self->blend;
                self->override_time = start;
                self->override_from = from;
                self->override_rate = (self->blend - self->override_end) / (static_cast<f32>(length) - start);
            }
        }
        if (!override->IsOverridden()) {
            value = self->blend;
        } else {
            f32 time = fn_710070d89c(CAnimationComponent_FindTrackByNameHash(animation, kBlendTrack));
            value = self->override_from - (time - self->override_time) * self->override_rate;
            self->blend = value;
            if (value <= self->override_end) {
                value = self->override_end;
                self->blend = value;
                self->overridden = false;
            }
        }
    }
    fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80), g_unk_71726dec08, value);
}
