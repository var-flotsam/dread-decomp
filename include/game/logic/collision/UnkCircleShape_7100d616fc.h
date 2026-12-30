#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCircle2D.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "types.h"

// A CCircleShape2D built by fn_7100d616fc from a circle. UnkLavaDropsShape_A2_b71 (game/UnkLavaDropsShape_A2_b71.h) is
// one built by fn_7100d6169c.
struct UnkCircleShape_7100d616fc {
    u8 field_0x0[0xb0];

    explicit UnkCircleShape_7100d616fc(const UnkCircle2D& circle) {
        fn_7100d616fc(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this), &circle);
    }
    ~UnkCircleShape_7100d616fc() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
};
