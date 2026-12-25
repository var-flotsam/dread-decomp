// Sets the translation of a transform node (include/game/UnkXformNode.h) when any component
// differs from the current one by more than 0.001: writes the matrix's translation column, marks
// the node dirty, passes the transform to the target (fn_71001c2480) and the new translation to
// the sphere at +0x80 (fn_7100216978).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSphere.h"
#include "game/UnkXformNode.h"

void fn_710020d4b8(UnkXformNode* self, const base::math::Vector3* v) {
    Transform* x = self->Xform();
    if (UNK_CHANGED(x->m[0][3], v->x) || UNK_CHANGED(x->m[1][3], v->y) || UNK_CHANGED(x->m[2][3], v->z)) {
        x->SetTranslation(*v);
        self->dirty_0xfa = 1;
        fn_71001c2480(self->target_0x108, x);
        fn_7100216978(UnkXformNodeSphere(self), v);
    }
}
