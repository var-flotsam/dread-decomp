#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRenderManager.h"
#include "types.h"

struct UnkSonarModel_ovb0085 {
    void** vtable;
    UnkSceneNode field_0x8;
    u8 pad_0x20[0x110];
    void* field_0x130;

    void vf_0x40(bool on) { reinterpret_cast<void (*)(UnkSonarModel_ovb0085*, bool)>(vtable[0x40 / 8])(this, on); }
    void vf_0x90(bool on) { reinterpret_cast<void (*)(UnkSonarModel_ovb0085*, bool)>(vtable[0x90 / 8])(this, on); }
};
static_assert(__builtin_offsetof(UnkSonarModel_ovb0085, field_0x130) == 0x130, "layout");
