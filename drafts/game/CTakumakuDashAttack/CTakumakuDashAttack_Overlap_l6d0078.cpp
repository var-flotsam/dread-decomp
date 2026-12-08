// CTakumakuDashAttack's unit (tools/tu_map.py): grows the owner's movement box towards the dash's end point
// (and 200 units up) and tests that box against the target's collision container. Names and layouts are
// placeholders.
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

// The movement area's box: its lower corner, then its upper corner as one pair.
struct UnkTakumakuDashCorner {
    f32 x;
    f32 y;
};

struct UnkTakumakuDashBounds {
    f32 x0;
    f32 y0;
    UnkTakumakuDashCorner high;
};

bool fn_7100864e34(UnkCollisionContainer* container, u32 mask, UnkCollisionShape* shape,
                   const base::math::Matrix44* xform, void* hits, bool flag);

bool fn_71006d0078(UnkTakumakuDashOverlap* self) {
    UnkShape* area = nullptr;
    if (void* movement = self->owner->field_0x1f8)
        area = fn_7100976588(static_cast<UnkFlagged*>(movement));
    bool hit = false;
    f32 x = 0.0f;
    if (!fn_7100d7c990(self->owner))
        return hit;
    UnkCollisionContainer* collision = fn_7100d7c990(self->owner)->field_0x2a0;
    if (!area || !collision || !fn_71010fc39c(self->field_0x30, &x))
        return hit;
    if (area->field_0x60)
        area->vf_0x98();
    const UnkTakumakuDashBounds& bounds = *reinterpret_cast<const UnkTakumakuDashBounds*>(&area->field_0x40);
    f32 lowX = bounds.x0;
    f32 lowY = bounds.y0;
    UnkTakumakuDashBounds box;
    box.high = bounds.high;
    UnkActor* owner = self->owner;
    f32 facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38)).m[2];
    s32 sign = (facing > 0.0f) - (facing < 0.0f);
    x += self->owner->field_0x37c * sign;
    f32 top = box.high.y + 200.0f;
    box.x0 = x > lowX ? lowX : x;
    box.y0 = top > lowY ? lowY : top;
    box.high.x = x < box.high.x ? box.high.x : x;
    box.high.y = top < box.high.y ? box.high.y : top;
    UnkCollisionShape shape;
    fn_7100d5e1f8(&shape, reinterpret_cast<const UnkBox2D*>(&box));
    hit = fn_7100864e34(collision, 0x30, &shape, &g_unk_7101a1a680, nullptr, false);
    fn_7100d5e2c8(&shape);
    return hit;
}
