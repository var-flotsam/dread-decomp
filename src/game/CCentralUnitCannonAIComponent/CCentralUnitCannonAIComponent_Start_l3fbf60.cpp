// CCentralUnitCannonAIComponent unit: starts the cannon: after the base's part, takes the owner's heading
// from its transform and moves the component's state machine to state 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/Matrix44.h"
#include "game/UnkStateMachine_71003fc1e4.h"
#include "types.h"

struct UnkCannonOwner_l3fbf60 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

struct UnkCannonAim_l3fbf60 {
    f32 heading[3];
    u8 pad_0xc[0xc];
    bool field_0x18;
};

struct UnkCannonAI_l3fbf60 {
    u8 pad_0x0[0x30];
    UnkCannonOwner_l3fbf60* owner;
    u8 pad_0x38[0x14680];
    UnkCannonAim_l3fbf60 aim;  // 0x146b8
    u8 pad_0x146d4[0x2a4];
    UnkStateMachine_71003fc1e4 machine;  // 0x14978
};
static_assert(__builtin_offsetof(UnkCannonAI_l3fbf60, aim) == 0x146b8, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fbf60, machine) == 0x14978, "layout");

void fn_71010fa290(char* self);

// CLEANUP(steering): empty barrier: FindState's, the states' address added to the component, not the machine
void fn_71003fbf60(UnkCannonAI_l3fbf60* self) {
    fn_71010fa290(reinterpret_cast<char*>(self));
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    f32 x = m.m[1];
    f32 heading = atan2f(m.m[5], x);
    self->aim.heading[0] = heading;
    self->aim.heading[1] = heading;
    self->aim.heading[2] = heading;
    self->machine.RequestState(1);
    self->aim.field_0x18 = false;
}
