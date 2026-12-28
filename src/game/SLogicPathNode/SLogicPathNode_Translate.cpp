// SLogicPathNode unit (unit 2657 of tools/tu_map.py): adds an offset to the position at +0x8 (the same code as
// src/game/SCameraRailNode/SCameraRailNode_Translate.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector3D;

struct UnkLogicPathPositioned {
    u8 pad_0x0[0x8];
    CVector3D position;
};

// All three sums before the stores, in this order, as the original allocates its registers.
void fn_7101059098(UnkLogicPathPositioned* self, const CVector3D* offset) {
    f32 x = self->position.x + offset->x;
    f32 y = self->position.y + offset->y;
    f32 z = self->position.z + offset->z;
    self->position = {x, y, z};
}
