// CMovableGrapplePointComponent's unit: turns (x, 0) by the owner's y angle and picks one of two
// parts of the large reflection singleton by the sign of the result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkGrappleOwner_l82a500 {
    u8 pad_0x0[0x38];
    Transform xform;
};

struct UnkGrappleComponent_l82a500 {
    u8 pad_0x0[0x30];
    UnkGrappleOwner_l82a500* owner;
};

struct UnkMovableGrapplePoint_A5_b70;

static inline void** SingletonPart_l82a500(u32 offset) {
    return reinterpret_cast<void**>(reinterpret_cast<char*>(&GameManagerIdTable()) + offset);
}

void** fn_710082a500(UnkMovableGrapplePoint_A5_b70* component, f32 x) {
    UnkGrappleComponent_l82a500* self = reinterpret_cast<UnkGrappleComponent_l82a500*>(component);
    UnkVec2Result v(x, 0.0f);
    f32 angleY = self->owner->xform.GetAngle().y;
    UnkVec2Result r = RotateVec2ByAngle(v, angleY);
    if (r.x >= 0.0f)
        return SingletonPart_l82a500(0xb50);
    return SingletonPart_l82a500(0xb48);
}
