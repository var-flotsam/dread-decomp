// Scales a six-float block by a factor that depends on how far the owner is from the position
// object along x: with the state word at +0x58 clear, the distance (absolute difference in x)
// divided by a range from the config at +0x50 gives a fraction clamped to [0, 1], which picks a
// value between the config's two limits. The block's x, y and z (at +0x60) are multiplied by it,
// and the result is stored twice in a row (+0x60..+0x74).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkActor.h"
#include "types.h"

struct UnkConfig {
    u8 pad_0x0[0xf8];
    f32 field_0xf8;
    f32 field_0xfc;
    f32 field_0x100;
};

struct UnkScaled {
    u8 pad_0x0[0x60];
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    f32 field_0x74;
};

struct UnkSelf_437fb4 {
    u8 pad_0x0[8];
    UnkActor* field_0x8;
    u8 pad_0x10[0x48];
    u32 field_0x58;
    u8 pad_0x5c[0x0];
};

struct UnkSelfCfg {
    u8 pad_0x0[0x50];
    UnkConfig* field_0x50;
};

void CChozoCommanderLandingSlamAttack_ScaleByTargetDistance(UnkSelf_437fb4* self, UnkScaled* block) {
    if (self->field_0x58 != 0)
        return;
    f32 own_x = self->field_0x8->field_0x44;
    UnkActor* target = fn_7100d7c990(self->field_0x8);
    f32 distance = fabsf(own_x - target->field_0x44);
    UnkConfig* config = reinterpret_cast<UnkSelfCfg*>(self)->field_0x50;
    f32 fraction = distance / config->field_0x100;
    f32 t = fraction <= 0.0f ? 0.0f : (fraction >= 1.0f ? 1.0f : fraction);
    f32 factor = config->field_0xf8 + (config->field_0xfc - config->field_0xf8) * t;
    f32 x = block->field_0x60 * factor;
    f32 y = factor * block->field_0x64;
    block->field_0x60 = x;
    f32 z = factor * block->field_0x68;
    block->field_0x64 = y;
    block->field_0x68 = z;
    block->field_0x6c = x;
    block->field_0x70 = y;
    block->field_0x74 = z;
}
