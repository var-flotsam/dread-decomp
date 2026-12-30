#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHandleRef_lc77fec.h"
#include "types.h"

// The collision hit fn_7100977e50 fills in (0x48 bytes). UnkCollisionHit_7101a20ed8 (game/UnkCollisionHit_7101a20ed8.h)
// and the other 0x48-byte hits its comment names are other views.
struct UnkCollisionHit_7100977e50 {
    UnkHandleRef_lc77fec field_0x0;
    UnkHandleRef_lc77fec field_0x8;
    s32 field_0x10;
    f32 field_0x14[12];

    UnkCollisionHit_7100977e50() : field_0x10(-1), field_0x14() {}
};
static_assert(sizeof(UnkCollisionHit_7100977e50) == 0x48, "UnkCollisionHit_7100977e50 layout");
