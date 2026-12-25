#pragma once

// The masks of an audio component's groups, none and every one (the low eight bits), each built on first use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMask.h"

inline const UnkMask& UnkMutedNone_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab30");
    return s;
}
inline const UnkMask& UnkMutedAll_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab50")(~UnkMutedNone_ldd6328().bits & 0xff);
    return s;
}
