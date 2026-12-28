// Sets the translation column of a node's 3x4 matrix: if any component differs from the new
// value by more than 0.001, stores all three, marks the node dirty, hands the new value to the
// embedded sphere (fn_7100216978) and forwards it to the target object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMatrixNode.h"
#include "game/UnkSphere.h"
#include "game/UnkTU290.h"

struct UnkTarget;
void fn_71001bdd50(UnkTarget* t, const base::math::Vector3* v);

void fn_710020ca64(UnkMatrixNode* self, const base::math::Vector3* v) {
    if (UNK_CHANGED(self->x_0x24, v->x) || UNK_CHANGED(self->y_0x34, v->y) ||
        UNK_CHANGED(self->z_0x44, v->z)) {
        const base::math::Vector3 p = *v;
        self->x_0x24 = p.x;
        self->y_0x34 = p.y;
        self->z_0x44 = p.z;
        self->dirty_0xfa = 1;
        fn_7100216978(&self->sphere_0x80, v);
        fn_71001bdd50(self->target_0x108, v);
    }
}
