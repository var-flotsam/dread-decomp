// Unit 224: setting a screen object's scale (+0x3c), unless every coordinate is within 0.001 of
// the current one; a change clears a flag (+0x1ac).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/UnkXformNode.h"
#include "types.h"

struct UnkScreenObject_710019c9f4 {
    u8 pad_0x0[0x30];
    base::math::Vector3 position;
    base::math::Vector3 scale;
    u8 pad_0x48[0x164];
    bool field_0x1ac;
};
static_assert(__builtin_offsetof(UnkScreenObject_710019c9f4, field_0x1ac) == 0x1ac, "");

static inline bool Near(f32 a, f32 b) {
    return b >= a - 0.001f && b <= a + 0.001f;
}

static inline bool Near(const base::math::Vector3& a, const base::math::Vector3& b) {
    return Near(a.x, b.x) && Near(a.y, b.y) && Near(a.z, b.z);
}

void fn_710019c9f4(UnkScreenObject_710019c9f4* self, const base::math::Vector3* scale) {
    if (Near(self->scale, *scale))
        return;
    self->field_0x1ac = false;
    self->scale = *scale;
}
