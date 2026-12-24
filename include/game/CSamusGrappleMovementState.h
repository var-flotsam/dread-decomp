// CSamusGrappleMovementState's unit (tools/tu_map.py unit 1461): shared declarations.
// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

namespace base { namespace reflection { struct UnkTunable; } }
extern base::reflection::UnkTunable g_tunable_samus_grapple_movement_state;

struct UnkGrappleState_b65a6;
struct UnkGrappleParams_b65a6;
void CSamusGrappleMovementState_SetParams(UnkGrappleState_b65a6* self, const UnkGrappleParams_b65a6* params);
