// Objects that hold a Transform at +0x40 (include/game/UnkXformNode.h) and a transform node at
// +0x28. Out-of-line angle and scale getters of three of them (each derives and caches the value
// on first use), and two that apply a transform to the node while keeping their own scale
// (fn_7100140f8c, fn_7100145f80).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"

struct UnkXformHolder_0x40 {
    u8 pad_0x0[0x28];
    char field_0x28[0x18];  // the transform node
    Transform xform;
};

base::math::Vector3 fn_71001413d4(UnkXformHolder_0x40* self) {
    return self->xform.GetAngle();
}

base::math::Vector3 fn_7100141444(UnkXformHolder_0x40* self) {
    return self->xform.GetScale();
}

base::math::Vector3 fn_7100146418(UnkXformHolder_0x40* self) {
    return self->xform.GetAngle();
}

base::math::Vector3 fn_7100146488(UnkXformHolder_0x40* self) {
    return self->xform.GetScale();
}

base::math::Vector3 fn_7100146f28(UnkXformHolder_0x40* self) {
    return self->xform.GetAngle();
}

base::math::Vector3 fn_7100146f98(UnkXformHolder_0x40* self) {
    return self->xform.GetScale();
}

void fn_71001f7220(char* node, const Transform* x);
void fn_7100207e9c(char* node, const Transform* x);

typedef void (*UnkXformApply)(char* node, const Transform* x);

template <UnkXformApply Apply>
static inline void ApplyKeepingScale(UnkXformHolder_0x40* self, const Transform* src) {
    Transform x(*src);
    base::math::Vector3 mine = self->xform.GetScale();
    char* node = self->field_0x28;
    base::math::Vector3 s = x.GetScale();
    if (UNK_CHANGED(mine.x, s.x) || UNK_CHANGED(mine.y, s.y) || UNK_CHANGED(mine.z, s.z))
        x.SetScale(mine);
    Apply(node, &x);
}

void fn_7100140f8c(UnkXformHolder_0x40* self, const Transform* src) {
    ApplyKeepingScale<fn_71001f7220>(self, src);
}

void fn_7100145f80(UnkXformHolder_0x40* self, const Transform* src) {
    ApplyKeepingScale<fn_7100207e9c>(self, src);
}
