// CGrabComponent unit (tools/tu_map.py unit 2709): per-frame update of a grab; advances both actors'
// animations and drops the grab when a side leaves its grab track.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CGrabComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkGrabComponent_ovb0057;
struct UnkGrabComponent_l13dbb4;

struct UnkGrabActor_l13dbb4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkGrabLink_l13dbb4 {
    u8 pad_0x0[0x10];
    UnkGrabActor_l13dbb4* target;  // 0x10
};

struct UnkGrabComponent_l13def8 {
    u8 pad_0x0[0x30];
    UnkGrabActor_l13dbb4* owner;  // 0x30
    u8 pad_0x38[0x98];
    UnkGrabLink_l13dbb4* field_0xd0;
    u8 pad_0xd8[0x10];
    s32 field_0xe8;
    u8 pad_0xec[0xc];
    s32 field_0xf8;
    u8 pad_0xfc[0xdc];
    bool field_0x1d8;
};
static_assert(__builtin_offsetof(UnkGrabComponent_l13def8, field_0xe8) == 0xe8, "layout");
static_assert(__builtin_offsetof(UnkGrabComponent_l13def8, field_0xf8) == 0xf8, "layout");
static_assert(__builtin_offsetof(UnkGrabComponent_l13def8, field_0x1d8) == 0x1d8, "layout");

void CGrabComponent_AdvanceGrabAnimations(UnkGrabComponent_l13dbb4* self, UnkGrabActor_l13dbb4* grabber,
                                          UnkGrabActor_l13dbb4* grabbed, f32 time);
void fn_710113e080(UnkGrabComponent_l13def8* self, UnkGrabActor_l13dbb4* grabber, f32 time);
struct UnkGrabComponent_l13e31c;
struct UnkGrabTarget_l13e31c;
struct UnkGrabber_l13e31c;
void fn_710113e31c(UnkGrabComponent_l13e31c* self, f32 dt, UnkGrabTarget_l13e31c* target, UnkGrabber_l13e31c* grabber);

// Each side must still be in its grab track.
static inline bool InGrabTracks_l13def8(UnkGrabComponent_l13def8* self) {
    if (!self->field_0xd0 || !self->field_0xd0->target)
        return false;
    UnkAnimationComponent* target_anim = self->field_0xd0->target->animation;
    UnkAnimationComponent* own_anim = self->owner->animation;
    return (!own_anim || fn_710117b348(own_anim, fn_7100cff148())) &&
           (!target_anim || fn_710117b348(target_anim, fn_7100cfe868()));
}

// False once the grab is dropped before the animations advance.
bool fn_710113def8(UnkGrabComponent_ovb0057* component, f32 time) {
    UnkGrabComponent_l13def8* self = reinterpret_cast<UnkGrabComponent_l13def8*>(component);
    if (self->field_0x1d8)
        return true;

    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && (!fn_710117b348(animation, fn_7100cff148()) ||
                      fn_71011782ec(self->owner->animation, 0xf4061ff25a2163d6ull))) {
        fn_710113b8cc(component);
        return false;
    }

    UnkGrabActor_l13dbb4* other = self->field_0xd0 ? self->field_0xd0->target : nullptr;
    s32 mode = self->field_0xf8;
    UnkGrabActor_l13dbb4* owner = self->owner;
    if (mode == 1)
        mode = 3;
    UnkGrabActor_l13dbb4* grabber;
    UnkGrabActor_l13dbb4* grabbed;
    switch (mode) {
    default:
        grabber = nullptr;
        grabbed = nullptr;
        break;
    case 2:
        grabber = owner;
        grabbed = other;
        break;
    case 3:
        grabber = other;
        grabbed = owner;
        break;
    }
    CGrabComponent_AdvanceGrabAnimations(reinterpret_cast<UnkGrabComponent_l13dbb4*>(self), grabber, grabbed, time);
    fn_710113e080(self, grabber, time);

    if (self->field_0xe8 == 2) {
        if (InGrabTracks_l13def8(self))
            fn_710113e31c(reinterpret_cast<UnkGrabComponent_l13e31c*>(self), time,
                          reinterpret_cast<UnkGrabTarget_l13e31c*>(grabbed),
                          reinterpret_cast<UnkGrabber_l13e31c*>(grabber));
        else
            fn_710113b8cc(component);
    }
    return true;
}
