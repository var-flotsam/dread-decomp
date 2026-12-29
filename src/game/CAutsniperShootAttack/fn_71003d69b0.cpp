// Advances the timer at 0x88 by `dt`; once it reaches the limit at 0xfc of the object at 0x28
// it is cleared and, unless the state at 0x50 is already 5, the autsniper switches to state 5:
// its AI component (when it is one) gets the flag at 0x27248, the component's byte at 0x179d is
// cleared, the counter at 0x9c is reset and the three follow-up steps run.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAutsniperAI_l3d5c7c.h"
#include "types.h"

struct UnkEntity_3d69b0 {
    u8 unk_0x0[0x240];
    UnkAutsniperAI_l3d5c7c* component;
};
struct UnkLimits_3d69b0 {
    u8 unk_0x0[0xfc];
    f32 limit;
};
struct UnkSelf_3d69b0 {
    u8 unk_0x0[8];
    UnkEntity_3d69b0* entity;
    u8 unk_0x10[0x18];
    UnkLimits_3d69b0* limits;
    u8 unk_0x30[0x20];
    s32 state;
    u8 unk_0x54[0x34];
    f32 timer;
    u8 unk_0x8c[0x10];
    u32 field_0x9c;
};

void fn_71003d7158(UnkSelf_3d69b0* self);
void fn_71003d7250(UnkSelf_3d69b0* self);
void fn_71003d7348(UnkSelf_3d69b0* self);

void CAutsniperShootAttack_TickBeforeShootTimerToState5(UnkSelf_3d69b0* self, f32 dt) {
    f32 timer = self->timer + dt;
    self->timer = timer;
    if (!(timer >= self->limits->limit))
        return;
    self->timer = 0.0f;
    if (self->state == 5)
        return;
    self->state = 5;
    UnkAutsniperAI_l3d5c7c* component = self->entity->component;
    UnkAutsniperAI_l3d5c7c* found =
        fn_710009d50c(component->refl_GetDynamicClass(), fn_71003da2e0()) ? component : nullptr;
    // Written through the possibly null result of the cast, as the original does.
    found->field_0x27248 = true;
    self->entity->component->field_0x179d = false;
    self->field_0x9c = 0;
    fn_71003d7158(self);
    fn_71003d7250(self);
    fn_71003d7348(self);
}
