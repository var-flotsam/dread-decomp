// behaviortree::CIsTargetInsideAreaOfInterestCondition unit (tools/tu_map.py, the name from reflection): true
// when the area that fn_7101102f3c finds for the owner's (+0x18) AI component (+0x240) contains (its virtual at
// vtable +0x50) the x and y of the position of the owner's target actor (fn_7100d7c990).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/UnkObject_7101102f3c.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAreaOfInterestCondition_b67a2 {
    u8 pad_0x0[0x18];
    UnkActor* owner;
};

bool CIsTargetInsideAreaOfInterestCondition_CheckTargetInsideArea(UnkAreaOfInterestCondition_b67a2* self) {
    UnkObject_7101102f3c* area = fn_7101102f3c(self->owner->field_0x240);
    UnkActor* target = fn_7100d7c990(self->owner);
    CVector2D point;
    f32 x = target->field_0x44;
    f32 y = target->field_0x54;
    f32 z = target->field_0x64;
    CVector3D position;
    position.x = x;
    position.y = y;
    position.z = z;
    fn_710007b430(&point, &position);
    return area->vf_0x50(&point);
}
