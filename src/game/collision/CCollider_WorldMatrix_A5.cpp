// game::logic::collision::CCollider's unit (tools/tu_map.py): a collider's two matrices (+0x6c and
// +0xac) in world space: times the parent's (its +0x8) when there is a parent (+0x158), as they are
// otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

struct UnkColliderParent_A5 {
    u8 pad_0x0[0x8];
    base::math::Matrix44 world;
};

struct UnkCollider_A5 {
    u8 pad_0x0[0x6c];
    base::math::Matrix44 local_a;  // 0x6c
    base::math::Matrix44 local_b;  // 0xac
    u8 pad_0xec[0x6c];
    UnkColliderParent_A5* parent;  // 0x158
};
static_assert(__builtin_offsetof(UnkCollider_A5, parent) == 0x158, "UnkCollider_A5 layout");

static inline base::math::Matrix44 Copy(const base::math::Matrix44& m) {
    base::math::Matrix44 r;
    base::math::CopyMatrix(&r, m);
    return r;
}

base::math::Matrix44 fn_7100d36a2c(UnkCollider_A5* self) {
    if (self->parent)
        return fn_71000127c8(self->local_a, self->parent->world);
    return Copy(self->local_a);
}

base::math::Matrix44 fn_7100d36ac4(UnkCollider_A5* self) {
    if (self->parent)
        return fn_71000127c8(self->local_b, self->parent->world);
    return Copy(self->local_b);
}
