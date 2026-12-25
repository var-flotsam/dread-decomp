// CInterpolationComponent unit: copies a transform's translation (mask bit 1) and its angles
// (bit 2, derived on demand) into +0x40 and +0x4c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkInterpolationXformState {
    u8 pad_0x0[0x40];
    base::math::Vector3 position;  // 0x40
    base::math::Vector3 angle;     // 0x4c
};

void CInterpolationComponent_CopyMaskedPosAngFromXform(UnkInterpolationXformState* self, Transform* xform, const u32* mask) {
    if (*mask & 1)
        self->position = xform->GetTranslation();
    if (*mask & 2)
        self->angle = xform->GetAngle();
}
