// behaviortree::CEmmyChaseAction unit (tools/tu_map.py unit 801): moves the chase blend towards its target
// (picked from the AI's list or the distance to the target), then lets an override-blend track drive it down
// and hands the result to the animation's property bag. Names and layouts are placeholders.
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

// The EMMY's AI component (CEmmyAIComponent).
struct UnkEmmyAI_l513898 : ReflectedObject {
    u8 pad_0x8[0x8];
    UnkEmmyCharClass_l513898* char_class;  // 0x10
    u8 pad_0x18[0x29ecc - 0x18];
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

struct UnkEmmyChaseAction_l513898 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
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

static inline UnkEmmyAI_l513898* AsEmmyAI(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_710053b934()) ? static_cast<UnkEmmyAI_l513898*>(object)
                                                                           : nullptr;
}

void fn_7100513898(UnkEmmyChaseAction_l513898* self, f32 dt, bool snap) {
    ReflectedObject* object = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (!object || !AsEmmyAI(object))
        return;
    UnkEmmyAI_l513898* ai = static_cast<UnkEmmyAI_l513898*>(object);
    UnkEmmyCharClass_l513898* char_class = ai->char_class;
    if (!char_class || !fn_710009d50c(char_class->refl_GetDynamicClass(), fn_710051e010()))
        return;

    f32 own_x = self->owner->field_0x44;
    f32 target_x = fn_7100d7c990(self->owner)->field_0x44;
    f32 far = char_class->vf_0xd8()->far;
    f32 near = char_class->vf_0xd8()->near;
    s32 substate = ai->substate;
    s32 state = ai->state;

    // Not chasing: the blend goes to 0. Chasing: the AI's list gives the target, or else the distance
    // to the target scaled between the tunables' two distances.
    f32 goal = 0.0f;
    bool idle = false;
    bool from_list = false;
    if (AsEmmyAI(static_cast<ReflectedObject*>(self->owner->field_0x240))->state == 2) {
        if (fn_710055b574(reinterpret_cast<UnkEmmyAILists_b46a1*>(ai), &self->target)) {
            from_list = true;
        } else {
            f32 distance = __builtin_fabsf(own_x - target_x);
            if (distance > near)
                goal = distance >= far ? 1.0f : (distance - near) / (far - near);
            self->target = goal;
        }
    } else {
        idle = true;
        self->target = goal;
    }

    if (snap) {
        self->rate = 5.0f / 6.0f;
        self->blend = self->target;
    } else {
        if (state == 1 && substate == 2)
            self->rate = 1.0f;
        else if (state == 2)
            self->rate = 5.0f / 6.0f;
        f32 rate = self->rate;
        fn_710055b5c8(reinterpret_cast<UnkEmmyAILists_b46a1*>(ai), &rate);
        f32 step = rate * dt;
        f32 blend = self->blend;
        f32 target = self->target;
        if (blend < target) {
            bool waited;
            if (self->direction == 1) {
                self->timer += dt;
                waited = self->timer >= 1.0f;
            } else {
                self->direction = 1;
                self->timer = 0.0f;
                waited = false;
            }
            if (idle | from_list | waited) {
                blend += step;
                self->blend = blend;
                if (blend > target)
                    self->blend = target;
            }
        } else if (blend > target) {
            bool waited;
            if (self->direction == -1) {
                self->timer += dt;
                waited = self->timer >= 0.0f;
            } else {
                self->direction = -1;
                self->timer = 0.0f;
                waited = true;
            }
            if (idle | from_list | waited) {
                blend -= step;
                self->blend = blend;
                if (blend < target)
                    self->blend = target;
            }
        } else if (self->direction == 0) {
            self->timer += dt;
        } else {
            self->direction = 0;
            self->timer = 0.0f;
        }
    }

    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!animation)
        return;
    UnkTrackQuery query;
    query.cls = fn_7100c43af8();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(animation, &query);
    f32 value;
    if (!query.result) {
        value = self->blend;
        self->overridden = false;
    } else {
        UnkBlendTrack_l513898* track = reinterpret_cast<UnkBlendTrack_l513898*>(query.result);
        if (!self->overridden) {
            f32 end = track->value;
            self->override_end = end;
            if (self->blend > end) {
                self->overridden = true;
                s32 length = fn_7101177da8(animation, kBlendTrack);
                f32 start = track->start_time;
                f32 from = self->blend;
                self->override_time = start;
                self->override_from = from;
                self->override_rate = (from - self->override_end) / ((f32)length - start);
            }
        }
        if (self->overridden) {
            f32 time = fn_710070d89c(CAnimationComponent_FindTrackByNameHash(animation, kBlendTrack));
            value = self->override_from - (time - self->override_time) * self->override_rate;
            self->blend = value;
            if (value <= self->override_end) {
                value = self->override_end;
                self->blend = value;
                self->overridden = false;
            }
        } else {
            value = self->blend;
        }
    }
    fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80), g_unk_71726dec08, value);
}
