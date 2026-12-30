#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/logic/collision/COBoxShape2D.h"
#include "types.h"

// A game::logic::collision::COBoxShape2D built by fn_7100d68324 and destroyed by fn_7100d6845c.
struct UnkOBoxShape2D_7100d68324 {
    void** vtable;
    u8 field_0x8[0xd0];

    explicit UnkOBoxShape2D_7100d68324(const UnkRotatedShapeDesc_a48fe0& desc) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this), &desc);
    }
    ~UnkOBoxShape2D_7100d68324() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
};
static_assert(sizeof(UnkOBoxShape2D_7100d68324) == 0xd8, "UnkOBoxShape2D_7100d68324 layout");
