// CGrabComponent unit (unit 2709): the per-frame grab update. Drops the target once it can no longer
// be grabbed, times and cancels a pending grab, then steps the grab of the actor held and of the
// holder.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CBombGun.h"
#include "game/CGrabComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSubAreaGuiCache.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2734.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassAllowSlowDownDutingGrabTrack.h"
#include "types.h"

// As src/game/CGrabComponent/CGrabComponent_Grab_ovb0057.cpp defines them.
struct UnkGrabComponent_ovb0057;
struct UnkGrabActor_ovb0057;
struct UnkGrabRequest_ovb0057;
UnkGrabRequest_ovb0057* CGrabComponent_FindRequestAcceptingActor(UnkGrabComponent_ovb0057* self, UnkGrabActor_ovb0057* other);
void CGrabComponent_RequestAnimAndClearTarget(UnkGrabComponent_ovb0057* self);
void fn_710113c304(UnkGrabComponent_ovb0057* self);
bool fn_710113def8(UnkGrabComponent_ovb0057* self, f32 dt);

// The slow-motion flags as bytes of the game manager's word at +0xc4.
struct UnkSlomoFlags_l13e82c {
    bool enabled;  // 0xc4
    u8 unk_0xc5;
    bool paused;  // 0xc6
};

struct UnkGrabState_l13e82c {
    u8 pad_0x0[0x70];
    s32 kind;
};

struct UnkGrabActor_l13e82c {
    u8 pad_0x0[0x1b8];
    UnkGrabState_l13e82c* state;  // 0x1b8
    u8 pad_0x1c0[0x60];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x184];
    f32 field_0x3ac;
};
static_assert(__builtin_offsetof(UnkGrabActor_l13e82c, field_0x3ac) == 0x3ac, "layout");

// A counted link to a grabbed or grabbing actor.
struct UnkGrabLink_l13e82c : UnkRefObject {
    UnkGrabActor_l13e82c* target;  // 0x10
};

struct UnkGrabComponent_l13e82c {
    u8 pad_0x0[0x30];
    UnkGrabActor_l13e82c* owner;  // 0x30
    u8 pad_0x38[0x90];
    UnkGrabLink_l13e82c* holder;  // 0xc8
    UnkGrabLink_l13e82c* held;    // 0xd0
    UnkGrabLink_l13e82c* target;  // 0xd8
    bool target_set;              // 0xe0
    u8 pad_0xe1[7];
    s32 state;  // 0xe8: 1 while a grab is pending
    u8 pad_0xec[4];
    WeakHandle* grabbed;  // 0xf0
    u8 pad_0xf8[0x88];
    u64 field_0x180;
    u32 field_0x188;
    u8 pad_0x18c[0x1c];
    f32 pending_time;  // 0x1a8
    u8 pad_0x1ac[0x2c];
    bool field_0x1d8;

    UnkGrabComponent_ovb0057* Grab() { return reinterpret_cast<UnkGrabComponent_ovb0057*>(this); }
};
static_assert(__builtin_offsetof(UnkGrabComponent_l13e82c, field_0x1d8) == 0x1d8, "layout");

static inline UnkGrabActor_l13e82c* Target(UnkGrabLink_l13e82c* link) {
    return link ? link->target : nullptr;
}

// Whether the current target can still be grabbed. The target is read again after the class check.
static inline bool CanStillGrab(UnkGrabComponent_l13e82c* self) {
    UnkGrabActor_l13e82c* target = Target(self->target);
    if (!target)
        return false;
    if (UnkAnimationComponent* anim = self->owner->animation) {
        if (!fn_710117b348(anim, fn_7100cef3e8()))
            return false;
        target = Target(self->target);
    }
    return CGrabComponent_FindRequestAcceptingActor(self->Grab(), reinterpret_cast<UnkGrabActor_ovb0057*>(target));
}

// The sub-area GUI cache, created on first use.
static inline UnkSubAreaGuiCache* GuiCache() {
    UnkSubAreaGuiCache* cache = g_unk_71727254f8;
    if (!cache) {
        cache = static_cast<UnkSubAreaGuiCache*>(AllocateObject(0x48, 0x3f));
        fn_710119d484(cache);
        g_unk_71727254f8 = cache;
    }
    return cache;
}

// The grab's time step: slowed down while slow motion is on, if the actor's class allows it.
// The actor is taken by reference: the original reads it only once slow motion is known to be on.
static inline f32 GrabDt(UnkGrabActor_l13e82c* const& actor, f32 dt) {
    UnkGameManager* manager = g_unk_7101d47310;
    const UnkSlomoFlags_l13e82c* slomo = reinterpret_cast<const UnkSlomoFlags_l13e82c*>(&manager->field_0xc4);
    if ((manager->field_0xc8 != 0 || manager->field_0x10c) && slomo->enabled && !slomo->paused &&
        fn_710117b348(actor->animation, CCharClassAllowSlowDownDutingGrabTrack::refl_GetClass()))
        dt = fn_71010d6858() * dt;
    return dt;
}

void fn_710113e82c(UnkGrabComponent_l13e82c* self, f32 dt) {
    if (self->target_set) {
        const bool grabbable = CanStillGrab(self);
        if (grabbable != self->target_set) {
            self->target_set = grabbable;
            if (!grabbable)
                CGrabComponent_RequestAnimAndClearTarget(self->Grab());
        }
    }

    if (!Target(self->holder) && !Target(self->held)) {
        self->pending_time += dt;
        if (self->state == 1 && self->grabbed && self->grabbed->target) {
            if (self->owner->field_0x3ac >= 0.0f || fn_710119dc88(GuiCache(), self->owner, true) ||
                (self->owner->state && self->owner->state->kind == 2) || Target(self->holder) || Target(self->held)) {
                // The grab can no longer happen: cancel it.
                self->state = 0;
                ResetRef(&self->grabbed);
                self->field_0x180 = 0;
                self->field_0x188 = 0;
            } else {
                fn_710113c304(self->Grab());
            }
        }
    }

    if (!Target(self->holder) && !Target(self->held))
        return;

    if (Target(self->held))
        fn_710113def8(self->Grab(), GrabDt(self->owner, dt));

    if (UnkGrabActor_l13e82c* holder = Target(self->holder)) {
        GrabDt(holder, dt);  // the result is unused
        if (!self->field_0x1d8) {
            UnkAnimationComponent* anim = self->owner->animation;
            if (anim && (!fn_710117b348(anim, fn_7100cfe868()) ||
                         fn_71011782ec(self->owner->animation, 0xf4061ff25a2163d6ull)))
                fn_710113b8cc(self->Grab());
        }
    }
}
