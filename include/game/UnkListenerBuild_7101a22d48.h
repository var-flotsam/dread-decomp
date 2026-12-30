#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/UnkListener_7101a22d48.h"

// Builds a listener in place: its vtable and three empty words.
static inline void BuildListener_7101a22d48(UnkListener_7101a22d48* listener) {
    listener->vtable = g_unk_7101a22d48 + 2;
    listener->field_0x8 = 0;
    listener->field_0x10 = 0;
    listener->field_0x18 = 0;
}
