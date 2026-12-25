// Sets the translation of a transform node (include/game/UnkXformNode.h) when any component
// differs from the current one by more than 0.001, passes it to the sphere at +0x80
// (fn_7100216978) and copies the node's matrix into the target's model (+0x78, matrix at +0x28).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSphere.h"
#include "game/UnkXformNode.h"

struct UnkXformModel {
    u8 pad_0x0[0x28];
    base::math::Matrix44 matrix;
};

void fn_71001f4434(UnkXformNode* self, const base::math::Vector3* v) {
    Transform* x = self->Xform();
    if (UNK_CHANGED(x->m[0][3], v->x) || UNK_CHANGED(x->m[1][3], v->y) || UNK_CHANGED(x->m[2][3], v->z)) {
        x->SetTranslation(*v);
        fn_7100216978(UnkXformNodeSphere(self), v);
        UnkXformTarget* target = self->target_0x108;
        const base::math::Matrix44& m = x->GetMatrix();
        base::math::CopyMatrix(&static_cast<UnkXformModel*>(target->field_0x78)->matrix, m);
    }
}
