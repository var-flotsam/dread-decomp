// Unit 1277 (CGrappleBeamComponent): per-frame advance of the beam. While the owner cannot fire it asks for
// state 1; otherwise it lengthens the beam and casts it along its direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CGrappleBeamComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"

#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkBeamState_l819b6c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};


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
    base::UnkCountedArray<UnkBeamState_l819b6c*, 16> states;
    s32 pending;
    bool busy;
};

// Switches from `current` to state `id` and clears the pending id.
static inline void SwitchState_l819b6c(UnkBeamMachine_l819b6c* self, s32 id, UnkBeamState_l819b6c* current) {
    if (!current || current->id != id) {
        if (UnkBeamState_l819b6c* next = base::FindState(self->states, id)) {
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

// Asks for state `id`; switches now unless the machine is busy.
static inline void RequestState_l819b6c(UnkBeamMachine_l819b6c* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    SwitchState_l819b6c(self, id, self->current);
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
    Vector3 direction;  // 0x40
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
struct UnkGrappleBeam_l8199a0;
bool fn_7100819d6c(UnkGrappleSm_b60* self);
void fn_71008199a0(UnkGrappleBeam_l8199a0* self);
// The original's unit defines it, so the compiler knows it doesn't keep the points' addresses; noescape says so here.
void fn_710081a6fc(UnkBeam_l819b6c* self);

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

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
    UnkGrappleBeam_l8199a0* beam = reinterpret_cast<UnkGrappleBeam_l8199a0*>(self);
    fn_71008199a0(beam);

    {
        const Vector3 end = Position(self->actor);
        const f32 x = end.x;
        const f32 y = end.y;
        const f32 z = end.z;
        const f32 max_length = tunable->max_length;
        const Vector3 reach = max_length * self->direction;
        const Vector3 origin(x + reach.x, y + reach.y, z + reach.z);
        fn_7100819e90(beam, &end, &origin, true, self->length, max_length, 1300.0f);
    }
    fn_710081a6fc(self);
}
