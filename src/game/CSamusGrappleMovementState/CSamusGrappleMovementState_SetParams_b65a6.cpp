// CSamusGrappleMovementState's unit: copies five words into the state at +0xb74.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGrappleParams_b65a6.h"
#include "types.h"

struct UnkGrappleState_b65a6 {
    u8 pad_0x0[0xb74];
    UnkGrappleParams_b65a6 params;
};

void CSamusGrappleMovementState_SetParams(UnkGrappleState_b65a6* self, const UnkGrappleParams_b65a6* params) { self->params = *params; }
