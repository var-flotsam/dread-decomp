// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU811.h"
#include "types.h"

struct UnkSlidingBlockMovement;
void fn_710092103c(UnkSlidingBlockMovement* movement, f32 intensity);

struct UnkSlidingBlockParams {
    u8 unk_0x0[0x68];
    f32 fMagnetSurfaceMaxIntensityOnGrappleNotAllowed;  // 0x68
};

struct CHangableGrappleMagnetSlidingBlockComponent {
    u8 unk_0x0[0x30];
    void* entity;
    u8 unk_0x38[0xa0 - 0x38];
    UnkSlidingBlockParams* params;
};

// Sets the block's magnet intensity: 1 when `full`, else the configured maximum.
void CHangableGrappleMagnetSlidingBlockComponent_SetMagnetIntensityByGrappleAllowed(CHangableGrappleMagnetSlidingBlockComponent* self, bool full) {
    UnkSlidingBlockMovement* movement = fn_710054a2cc(self->entity);
    if (!full)
        fn_710092103c(movement, self->params->fMagnetSurfaceMaxIntensityOnGrappleNotAllowed);
    else
        fn_710092103c(movement, 1.0f);
}
