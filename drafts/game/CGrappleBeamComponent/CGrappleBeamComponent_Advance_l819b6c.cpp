// Unit 1277 (CGrappleBeamComponent): per-frame step of the beam. When the owner's character class is the
// cant-fire track it just asks for state 1; otherwise it advances the beam distance and re-aims it.
// Names and layouts are placeholders.
#include "base/math/Vector3.h"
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

    static const s32 kNoState = 5;

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkBeamState_l819b6c* cur = current;
        if (!cur || cur->id != id) {
            if (UnkBeamState_l819b6c* next = FindStateById(states, count, id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};

struct UnkBeamOwner_l819b6c {
    u8 pad_0x0[0x10];
    UnkActor* actor;
};

struct UnkBeam_l819b6c {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0x8];
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    u8 pad_0x4c[0x230 - 0x4c];
    UnkBeamOwner_l819b6c* owner;
    u8 pad_0x238[0x480 - 0x238];
    UnkBeamMachine_l819b6c machine;
    u8 pad_0x530[0x538 - 0x530];
    f32 distance;
    f32 previousDistance;
    f32 startDistance;
};
static_assert(__builtin_offsetof(UnkBeam_l819b6c, machine) == 0x480, "layout");
static_assert(__builtin_offsetof(UnkBeam_l819b6c, distance) == 0x538, "layout");

struct UnkBeamTunable_l819b6c {
    u8 pad_0x0[0x24];
    f32 speed;
    u8 pad_0x28[4];
    f32 maxDistance;
};

bool fn_7100819d6c(UnkBeam_l819b6c* self);
void fn_71008199a0(UnkBeam_l819b6c* self);
void fn_7100819e90(UnkBeam_l819b6c* self, base::math::Vector3* from, base::math::Vector3* to, bool flag, f32 distance,
                   f32 limit, f32 range);
void fn_710081a6fc(UnkBeam_l819b6c* self);

void fn_7100819b6c(UnkBeam_l819b6c* self, f32 dt) {
    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(self->owner->actor->field_0x220);
    if (fn_710117b348(anim, fn_7100cf0d38())) {
        self->machine.RequestState(1);
        return;
    }
    if (fn_7100819d6c(self))
        return;

    const UnkBeamTunable_l819b6c* tunable = reinterpret_cast<const UnkBeamTunable_l819b6c*>(&g_unk_71727232d8);
    f32 old = self->distance;
    f32 next = old + tunable->speed * dt;
    self->previousDistance = old;
    self->distance = tunable->maxDistance < next ? tunable->maxDistance : next;
    self->startDistance = self->distance;
    fn_71008199a0(self);

    base::math::Vector3 from = reinterpret_cast<const Transform*>(self->actor->field_0x38)->GetTranslation();
    f32 limit = tunable->maxDistance;
    base::math::Vector3 to(from.x + limit * self->dirX, from.y + limit * self->dirY, from.z + limit * self->dirZ);
    fn_7100819e90(self, &from, &to, true, self->distance, limit, 1300.0f);
    fn_710081a6fc(self);
}
