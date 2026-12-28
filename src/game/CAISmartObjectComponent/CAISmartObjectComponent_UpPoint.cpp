// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkUnit443Vec3.h"
#include "types.h"
#include "base/math/Matrix44.h"

struct UnkUnit443Owner {
    u8 unk_0x0[0x38];
    base::math::Matrix44 xform;
};

struct UnkUnit443Params {
    u8 unk_0x0[0x58];
    f32 height;
};

struct UnkUnit443Self {
    u8 unk_0x0[0x30];
    UnkUnit443Owner* owner;
    u8 unk_0x38[0x8];
    UnkUnit443Params* params;
};

UnkUnit443Vec3 CAISmartObjectComponent_GetUseOffsetPosition(const UnkUnit443Self* self) {
    UnkUnit443Owner* owner = self->owner;
    UnkUnit443Vec3 pos(owner->xform.m[3], owner->xform.m[7], owner->xform.m[11]);
    const base::math::Matrix44& m = fn_710002614c(&owner->xform);
    UnkUnit443Vec3 up(m.m[1], m.m[5], m.m[9]);
    return pos + up * self->params->height;
}
