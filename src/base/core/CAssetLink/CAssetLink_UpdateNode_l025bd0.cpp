// Unit 32 (tools/tu_map.py): updates a transform-hierarchy node from its parent's matrix when its
// listener accepts, resets its angles (flag at +0xce) and tells the listener.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkTransformNode;
struct UnkXformNode_l025df8;
struct UnkXformRecord_l025df8;

// A transform made from a matrix alone, copied word by word: angles and scale are derived on first use.
struct UnkMatrixTransform_l025bd0 : Transform {
    UnkMatrixTransform_l025bd0(base::math::Matrix44 matrix) {
        base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(m), matrix);
        angle.x = 0.0f;
        angle.y = 0.0f;
        angle.z = 0.0f;
        scale.x = 0.0f;
        scale.y = 0.0f;
        scale.z = 0.0f;
        flags = 8;
    }
};

struct UnkTransformListener_l025bd0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(Transform* xform);
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool vf_0x30();
};

struct UnkTransformNodeView_l025bd0 {
    UnkTransformNodeView_l025bd0* parent;    // +0x0
    u8 pad_0x8[0x18];
    UnkTransformListener_l025bd0* listener;  // +0x20
    Transform xform;                         // +0x28
    u8 pad_0x84[0x4a];
    u8 field_0xce;                           // +0xce
};
static_assert(__builtin_offsetof(UnkTransformNodeView_l025bd0, field_0xce) == 0xce, "layout");

void fn_7100025df8(UnkXformNode_l025df8* self, const UnkXformRecord_l025df8& fallback);

bool fn_7100025bd0(UnkTransformNode* node) {
    UnkTransformNodeView_l025bd0* self = reinterpret_cast<UnkTransformNodeView_l025bd0*>(node);
    if (!self->listener->vf_0x30())
        return false;
    fn_7100025df8(reinterpret_cast<UnkXformNode_l025df8*>(node),
                  reinterpret_cast<const UnkXformRecord_l025df8&>(
                      static_cast<const Transform&>(UnkMatrixTransform_l025bd0(self->parent->xform.GetMatrix()))));
    if (self->field_0xce)
        self->xform.SetAngle(reinterpret_cast<const base::math::Vector3&>(g_unk_710164779c));
    self->listener->vf_0x10(&self->xform);
    return true;
}
