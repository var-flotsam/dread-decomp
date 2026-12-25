// Unit 224: setting a screen object's position (+0x30), unless every coordinate is within 0.001 of
// the current one; a change clears a flag (+0x1ac) and stores the x and y moved by half a pixel, z = 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/UnkTU53.h"
#include "types.h"

struct UnkScreenObject_710019c90c {
    u8 pad_0x0[0x30];
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0x3c[0x170];
    bool field_0x1ac;
};
static_assert(__builtin_offsetof(UnkScreenObject_710019c90c, field_0x1ac) == 0x1ac, "");

struct UnkPos_710019c90c {
    f32 x, y, z;
};

static inline bool Near(f32 a, f32 b) {
    return b >= a - 0.001f && b <= a + 0.001f;
}

void fn_710019c90c(UnkScreenObject_710019c90c* self, const UnkPos_710019c90c* pos) {
    if (Near(self->x, pos->x) && Near(self->y, pos->y) && Near(self->z, pos->z))
        return;
    self->field_0x1ac = false;
    f32 x = fn_71000768c0(pos->x);
    f32 y = fn_71000768f0(pos->y);
    self->x = x;
    self->y = y;
    self->z = 0.0f;
}
