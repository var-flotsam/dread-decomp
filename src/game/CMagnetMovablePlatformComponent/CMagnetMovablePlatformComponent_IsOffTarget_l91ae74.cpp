// CMagnetMovablePlatformComponent: whether the platform position differs from the target on any axis (tolerance ~1e-3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMagnetOwner_l91ae74 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
};

struct UnkMagnetPlatform_l91ae74 {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l91ae74* owner;
    u8 pad_0x38[0x70];
    f32 targetX;
    u8 pad_0xac[0xc];
    f32 targetY;
    u8 pad_0xbc[0xc];
    f32 targetZ;
};

static inline bool NearlyEqual_l91ae74(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710091ae74(UnkMagnetPlatform_l91ae74* self) {
    UnkMagnetOwner_l91ae74* o = self->owner;
    if (!NearlyEqual_l91ae74(o->x, self->targetX))
        return true;
    if (!NearlyEqual_l91ae74(o->y, self->targetY))
        return true;
    return !NearlyEqual_l91ae74(o->z, self->targetZ);
}
