#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/logic/collision/CCircleShape2D.h"
#include "types.h"

// A CCircleShape2D built by fn_7100d61664 and destroyed in place. UnkCircleShape_7100d616fc
// (game/logic/collision/UnkCircleShape_7100d616fc.h) is one built by fn_7100d616fc and UnkLavaDropsShape_A2_b71
// (game/UnkLavaDropsShape_A2_b71.h) one built by fn_7100d6169c. UnkSphereShape_ovb0135
// (game/logic/collision/UnkSphereShape_ovb0135.h) is another view, with the vtable.
struct UnkCircleShape_7100d61664 {
    u8 field_0x0[0xb0];

    UnkCircleShape_7100d61664() { fn_7100d61664(this); }
    ~UnkCircleShape_7100d61664() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
    void SetRadius(f32 radius) { fn_7100d618f8(reinterpret_cast<UnkSphereShape_ovb0135*>(this), radius); }
};
