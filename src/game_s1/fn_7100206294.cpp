// Sets the matrix of a transform node (include/game/UnkXformNode.h) when it differs from the
// current one (read through fn_710002614c): copies it in, marks the matrix valid and clears the
// flags in g_unk_716e598cf0, marks the node dirty, then hands the position from the node's
// virtual at 0x98 to the sphere at +0x80 (fn_7100216978).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSphere.h"
#include "game/UnkXformNode.h"

extern u32 g_unk_716e598cf0 __attribute__((visibility("hidden")));

struct UnkXformNodeVtbl {
    u8 pad_0x0[0x98];
    base::math::Vector3 (*vf_0x98)(UnkXformNode* self);
};

void fn_7100206294(UnkXformNode* self, const base::math::Matrix44* m) {
    Transform* x = self->Xform();
    if (__builtin_memcmp(&x->GetMatrix(), m, sizeof(base::math::Matrix44)) == 0)
        return;
    for (int i = 0; i < 16; ++i)
        (&x->m[0][0])[i] = m->m[i];
    self->flags_0x70 = (self->flags_0x70 | 8) & ~g_unk_716e598cf0;
    self->dirty_0xfa = 1;
    UnkSphere* sphere = UnkXformNodeSphere(self);
    base::math::Vector3 pos = (*reinterpret_cast<UnkXformNodeVtbl**>(self))->vf_0x98(self);
    fn_7100216978(sphere, &pos);
}

// The target's position and the two flags that make it the node's.
struct UnkXformTargetPosition {
    u8 pad_0x0[0xa8];
    base::math::Vector3 position_0xa8;
    u8 pad_0xb4[0x1c9];
    bool field_0x27d;
    bool field_0x27e;
};

base::math::Vector3 fn_7100206154(UnkXformNode* self) {
    auto* target = reinterpret_cast<UnkXformTargetPosition*>(self->target_0x108);
    if (target->field_0x27d && target->field_0x27e)
        return target->position_0xa8;
    return self->Xform()->GetTranslation();
}
