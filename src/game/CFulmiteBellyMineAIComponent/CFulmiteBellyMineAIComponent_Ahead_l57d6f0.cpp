// CFulmiteBellyMineAIComponent unit (tools/tu_map.py unit 826): whether the point ahead of the owner (along the
// mine's direction, at its radius plus 50) lies in the central unit's tracked shape, flipped by the mine's
// flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkCentralShapeTest_A3_b70.h"

// The owner: its matrix translation (+0x44/+0x54/+0x64) and a radius at +0x37c.
struct UnkMineOwner_l57d6f0 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
    u8 pad_0x68[0x314];
    f32 radius;
};
static_assert(__builtin_offsetof(UnkMineOwner_l57d6f0, radius) == 0x37c, "layout");

struct UnkMineAI_l57d6f0 {
    u8 pad_0x0[0x30];
    UnkMineOwner_l57d6f0* owner;
    u8 pad_0x38[0x146d8];
    f32 dir_x;
    f32 dir_y;
    u8 pad_0x14718[0x39];
    u8 flipped;
};
static_assert(__builtin_offsetof(UnkMineAI_l57d6f0, dir_x) == 0x14710, "layout");
static_assert(__builtin_offsetof(UnkMineAI_l57d6f0, flipped) == 0x14751, "layout");

bool fn_710057d6f0(UnkMineAI_l57d6f0* self) {
    bool hit = CentralShapeTest_A3_b70([self] {
        const UnkMineOwner_l57d6f0* owner = self->owner;
        f32 x = owner->x;
        f32 y = owner->y;
        f32 z = owner->z;
        f32 dist = owner->radius + 50.0f;
        f32 dx = self->dir_x * dist;
        f32 dy = self->dir_y * dist;
        f32 dz = dist * 0.0f;
        base::math::CVector3D r;
        r.x = x + dx;
        r.y = y + dy;
        r.z = z + dz;
        return r;
    });
    return hit ^ (self->flipped != 0);
}
