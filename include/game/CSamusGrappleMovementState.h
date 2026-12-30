// CSamusGrappleMovementState's unit (tools/tu_map.py unit 1461): shared declarations.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#pragma once

#include "types.h"

namespace CSamusGrappleMovementState { class CTunableSamusGrappleMovementState; }
// Only named here: fn_7100986010, fn_71009e29ec and fn_71009e4988 match only without the whole type,
// fn_710098349c only with it.
extern CSamusGrappleMovementState::CTunableSamusGrappleMovementState g_tunable_samus_grapple_movement_state;

struct UnkGrappleState_b65a6;
struct UnkGrappleParams_b65a6;
void CSamusGrappleMovementState_SetParams(UnkGrappleState_b65a6* self, const UnkGrappleParams_b65a6* params);
