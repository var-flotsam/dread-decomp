// Starts the charge: sets the rate at +0x7c (the tunable rate for the current mode times the value at
// +0x5f8, divided by the scale object's), flags the owner's objects at +0x1b8 and +0x2a0, runs
// fn_71005026d0 with the tunable's start value, clears the flag at +0x5e4 and passes the component to
// fn_7100de9540.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCollisionComponent.h"
#include "game/CEmmyWaveMovementComponent.h"
#include "game/CProjectileMovement.h"
#include "game/UnkGameManager.h"
#include "game_s2/UnkChargeComponent.h"

extern base::global::CStrId g_unk_71726ddc48 __attribute__((visibility("hidden")));

struct UnkSelf;

void fn_7100502628(UnkChargeComponent* self) {
    f32 rate = self->field_0x579 ? g_tunable_emmy_ai_component.field_0xac : g_tunable_emmy_ai_component.field_0xa8;
    self->field_0x7c = rate * self->field_0x5f8 / self->field_0x5d0->field_0xd4;
    fn_7100ac3880(reinterpret_cast<UnkSelf*>(self));
    if (self->field_0x30->field_0x1b8)
        self->field_0x30->field_0x1b8->field_0x64 = 1;
    if (void* object = self->field_0x30->field_0x2a0)
        fn_71008618cc(object);
    CEmmyWaveMovementComponent_SetSizeAndRescaleShapeAndFX(self, 1, g_tunable_emmy_ai_component.field_0x9c);
    self->field_0x5e4 = 0;
    fn_7100de9540(g_unk_7101d47310, g_unk_71726ddc48, reinterpret_cast<UnkWeakTarget*>(self));
}
