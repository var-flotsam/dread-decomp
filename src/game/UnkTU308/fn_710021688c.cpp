// Unit 308: the constructor of a sphere (game/UnkSphere.h) from a radius and a position.
#include "game/UnkSphere.h"
#include "game/UnkTU308.h"
#include "types.h"

extern char g_unk_7101a20220[];

void fn_710021688c(f32 radius, UnkSphere* self, const base::math::Vector3* position) {
    self->radius = radius;
    self->vtable = g_unk_7101a20220 + 0x10;
    self->offset = base::math::Vector3(0.0f, 0.0f, 0.0f);
    self->pos = *position;
    if (radius >= 0.0f) {
        self->field_0x24 = 0.0f;
        self->field_0x28 = radius;
        self->field_0x2c = 0.0f;
        self->base_radius = radius;
    }
    const s64 fixed = (s64)(radius * 10000.0f);
    self->cell[0] = (s32)(self->pos.x * 10.0f);
    self->cell[1] = (s32)(self->pos.y * 10.0f);
    self->cell[2] = (s32)(self->pos.z * 10.0f);
    self->radius_fixed = fixed;
    self->field_0x4c = fixed == 0;
    self->field_0x4d = false;
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
