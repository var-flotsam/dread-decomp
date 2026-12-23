// Unit 1277 (CGrappleBeamComponent): per-frame advance of the beam. While the owner cannot fire it asks for
// state 1; otherwise it lengthens the beam and casts it along its direction. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CGrappleBeamComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkBeamState_l819b6c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkBeamState_l819b6c* __attribute__((aligned(4))) UnkBeamStatePtr_l819b6c;

struct UnkBeamMachine_l819b6c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkBeamState_l819b6c* previous, UnkBeamState_l819b6c* next);
    virtual void vf_0x28(UnkBeamState_l819b6c* current, UnkBeamState_l819b6c* next);

    u64 field_0x8;
    UnkBeamState_l819b6c* current;
    UnkBeamState_l819b6c* previous;
    u32 count;
    UnkBeamStatePtr_l819b6c states[16];
    s32 pending;
    bool busy;
};

static inline void RequestState_l819b6c(UnkBeamMachine_l819b6c* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkBeamState_l819b6c* current = self->current;
    if (!current || current->id != id) {
        if (UnkBeamState_l819b6c* next = FindStateById(self->states, self->count, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 5);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 5;
}

struct UnkBeamOwnerObj_l819b6c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkBeamLink_l819b6c {
    u8 pad_0x0[0x10];
    UnkBeamOwnerObj_l819b6c* owner;  // 0x10
};

struct UnkBeam_l819b6c {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x8];
    f32 direction_x;  // 0x40
    f32 direction_y;
    f32 direction_z;
    u8 pad_0x4c[0x230 - 0x4c];
    UnkBeamLink_l819b6c* link;  // 0x230
    u8 pad_0x238[0x480 - 0x238];
    UnkBeamMachine_l819b6c machine;  // 0x480
    u8 pad_0x530[0x538 - 0x530];
    f32 length;           // 0x538
    f32 previous_length;  // 0x53c
    f32 field_0x540;
};
static_assert(__builtin_offsetof(UnkBeam_l819b6c, machine) == 0x480, "layout");
static_assert(__builtin_offsetof(UnkBeam_l819b6c, length) == 0x538, "layout");

// The tunables (CTunableGrappleBeamComponent).
struct UnkBeamTunable_l819b6c {
    u8 pad_0x0[0x24];
    f32 advance_speed;  // fAdvanceSpeed
    f32 retract_speed;  // fRetractSpeed
    f32 max_length;     // 0x2c
};
static inline const UnkBeamTunable_l819b6c* Tunable_l819b6c() {
    return reinterpret_cast<const UnkBeamTunable_l819b6c*>(&g_tunable_grapple_beam_component);
}

struct UnkGrappleSm_b60;
bool fn_7100819d6c(UnkGrappleSm_b60* self);
void fn_71008199a0(UnkBeam_l819b6c* self);
// Only reads the two points during the call, so the caller may still tail-call afterwards.
void fn_7100819e90(UnkBeam_l819b6c* self, __attribute__((noescape)) base::math::Vector3* from,
                   __attribute__((noescape)) base::math::Vector3* to, bool flag, f32 length,
                   f32 max_length, f32 range);
void fn_710081a6fc(UnkBeam_l819b6c* self);

void fn_7100819b6c(UnkBeam_l819b6c* self, f32 dt) {
    if (fn_710117b348(self->link->owner->animation, fn_7100cf0d38())) {
        RequestState_l819b6c(&self->machine, 1);
        return;
    }
    if (fn_7100819d6c(reinterpret_cast<UnkGrappleSm_b60*>(self)))
        return;

    const UnkBeamTunable_l819b6c* tunable = Tunable_l819b6c();
    f32 length = self->length;
    f32 advanced = length + tunable->advance_speed * dt;
    f32 limit = tunable->max_length;
    self->previous_length = length;
    self->field_0x540 = self->length = limit < advanced ? limit : advanced;
    fn_71008199a0(self);

    base::math::Vector3 from = reinterpret_cast<const Transform*>(self->actor->field_0x38)->GetTranslation();
    f32 max_length = tunable->max_length;
    base::math::Vector3 to(max_length * self->direction_x + from.x, max_length * self->direction_y + from.y,
                           max_length * self->direction_z + from.z);
    fn_7100819e90(self, &from, &to, true, self->length, max_length, 1300.0f);
    fn_710081a6fc(self);
}
