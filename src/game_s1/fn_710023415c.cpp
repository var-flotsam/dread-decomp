// Sets the rotation angles of the Transform at +0x38 (include/game/UnkXformNode.h) and, when
// asked, reports the change through the owner's virtual at 0x118 (with the code 2).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"

struct UnkXformOwner_0x38;

struct UnkXformChange {
    u32 kind;
};

struct UnkXformOwner_0x38Vtbl {
    u8 pad_0x0[0x118];
    void (*vf_0x118)(UnkXformOwner_0x38* self, Transform* x, UnkXformChange* change);
};

struct UnkXformOwner_0x38 {
    UnkXformOwner_0x38Vtbl* vtbl;
    u8 pad_0x8[0x30];
    Transform xform;
};

void fn_710023415c(UnkXformOwner_0x38* self, const base::math::Vector3* v, bool notify) {
    self->xform.SetAngle(*v);
    if (notify) {
        UnkXformChange change;
        change.kind = 2;
        self->vtbl->vf_0x118(self, &self->xform, &change);
    }
}
