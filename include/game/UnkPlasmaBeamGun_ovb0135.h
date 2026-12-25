#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The plasma beam's effects: registered with the model manager's effect cache once (flag at +0x1870)
// before the base's step (fn_71008548bc), released again before the other base step (fn_7100854db8).
struct UnkPlasmaBeamGun_ovb0135 {
    u8 pad_0x0[0x1870];
    bool fx_registered;  // 0x1870
};

// Registers the effects with the cache (src/game/CPowerBeamGun/CPowerBeamGun_RegisterFx_l8548bc.cpp).
void CPowerBeamGun_PreloadEffects(UnkPlasmaBeamGun_ovb0135* self);
void CPowerBeamGun_ReleaseEffects(UnkPlasmaBeamGun_ovb0135* self);
