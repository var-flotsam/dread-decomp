// CTakumakuDashAttack's unit (tools/tu_map.py): grows the owner's movement box towards the dash's end point
// (and 200 units up) and tests that box against the target's collision container.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkBox2D.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkShape.h"
#include "game/UnkTU2702.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "types.h"

struct UnkTakumakuDashOverlap {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x20];
    void* field_0x30;
};

// The movement area's box: its lower corner, then its upper corner.
struct UnkTakumakuDashBounds {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

struct UnkCollisionContainer_l864e34;
struct UnkMtx44;
bool fn_7100864e34(UnkCollisionContainer_l864e34* container, u32 mask, UnkShape* shape, const UnkMtx44* xform,
                   void* hits, u32 flag);

bool fn_71006d0078(UnkTakumakuDashOverlap* self) {
    UnkShape* area = nullptr;
    if (void* movement = self->owner->field_0x1f8)
        area = fn_7100976588(static_cast<UnkFlagged*>(movement));
    UnkCollisionContainer* collision =
        fn_7100d7c990(self->owner) ? fn_7100d7c990(self->owner)->field_0x2a0 : nullptr;
    bool hit = false;
    f32 x = 0.0f;
    if (area && collision && fn_71010fc39c(self->field_0x30, &x)) {
        if (area->field_0x60)
            area->vf_0x98();
        const UnkTakumakuDashBounds& bounds = *reinterpret_cast<const UnkTakumakuDashBounds*>(&area->field_0x40);
        f32 lowX = bounds.x0;
        f32 lowY = bounds.y0;
        UnkTakumakuDashBounds box;
        box.x1 = bounds.x1;
        box.y1 = bounds.y1;
        f32 facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2];
        f32 sign = (facing > 0.0f) - (facing < 0.0f);
        x += self->owner->field_0x37c * sign;
        f32 top = box.y1 + 200.0f;
        box.x0 = x > lowX ? lowX : x;
        box.y0 = top > lowY ? lowY : top;
        box.x1 = x < box.x1 ? box.x1 : x;
        box.y1 = top < box.y1 ? box.y1 : top;
        UnkCollisionShape shape;
        fn_7100d5e1f8(&shape, reinterpret_cast<const UnkBox2D*>(&box));
        hit = fn_7100864e34(reinterpret_cast<UnkCollisionContainer_l864e34*>(collision), 0x30,
                            reinterpret_cast<UnkShape*>(&shape),
                            reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), nullptr, 0);
        fn_7100d5e2c8(&shape);
    }
    return hit;
}
