// CCharClassFanComponent: reads the node's z angle, rotates a reference vector by it and passes the
// scaled half-vector's projection on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "game/CCharClassBaseTriggerComponent.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"

struct UnkMat4f;
extern const base::math::Vector3 g_unk_710164ae30 __attribute__((visibility("hidden")));

struct UnkFanNode {
    u8 pad_0x0[0x38];
    Transform xform_0x38;
};

struct UnkFanComponent {
    u8 pad_0x0[0x30];
    UnkFanNode* node_0x30;
    u8 pad_0x38[0xac0 - 0x38];
    f32 field_0xac0;
    u8 pad_0xac4[0xacc - 0xac4];
    f32 field_0xacc;
    base::math::Vector3 field_0xad0;
};
static_assert(__builtin_offsetof(UnkFanComponent, field_0xad0) == 0xad0, "layout");
static_assert(__builtin_offsetof(UnkFanNode, xform_0x38.flags) == 0x90, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
void fn_710087f018(UnkFanComponent* self) {
    UnkFanNode* node = self->node_0x30;
    if (!node)
        return;
    f32 angle = node->xform_0x38.GetAngle().z;
    base::math::Matrix44 rot = MakeRotationMatrixZ(angle);
    base::math::CVector2D proj;
    {
        base::math::Vector3 half;
        base::math::Vector3 dir = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rot), &g_unk_710164ae30);
        f32 s = self->field_0xac0;
        f32 x = s * dir.x;
        f32 y = s * dir.y;
        f32 z = s * dir.z;
        half.x = x * 0.5f;
        half.y = y * 0.5f;
        half.z = z * 0.5f;
        fn_710007b430(&proj, reinterpret_cast<const base::math::CVector3D*>(&half));
    }
    base::math::Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rot), &g_unk_710164ae30);
    self->field_0xad0 = moved;
    fn_7100a48fe0(self, angle, self->field_0xac0, self->field_0xacc, &proj);
}
