// CCharacterMovement unit (tools/tu_map.py, the name from reflection): asks the object at +0x158 of the
// owner for a pair of 3D vectors (virtual slot 5, given its sub-object at +8), projects both onto the
// XY plane and returns the negated Y of the first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkBox3.h"
#include "game/UnkShape.h"
#include "types.h"

using base::math::CVector2D;

struct UnkMovementShape7c88 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBox3 vf_0x28(void* sub);
    char field_0x8[8];
};

f32 fn_7100977c88(void*, char* owner) {
    UnkMovementShape7c88* shape =
        reinterpret_cast<UnkMovementShape7c88*>(reinterpret_cast<UnkShape*>(owner)->field_0x158);
    CVector2D xy[2];
    UnkBox3 pair = shape->vf_0x28(shape->field_0x8);
    fn_710007b430(&xy[0], &pair.min);
    fn_710007b430(&xy[1], &pair.max);
    return 0.0f - xy[0].y;
}
