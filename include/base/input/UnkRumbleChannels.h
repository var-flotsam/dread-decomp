#pragma once

// A set of rumble channels (one bit each, five channels), and the two sets the rumble manager's unit (tools/tu_map.py
// unit 51) keeps as guarded function-local statics: none, and all five. The constructor isn't constexpr, so even
// the empty set is built under its guard.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumbleChannels {
    u32 bits;
    UnkRumbleChannels() : bits(0) {}
    UnkRumbleChannels(u32 b) : bits(b) {}
    UnkRumbleChannels(const UnkRumbleChannels& o) : bits(o.bits) {}
};

inline const UnkRumbleChannels& UnkRumbleChannelsNone() {
    static UnkRumbleChannels s_none asm("g_unk_7101d58738");
    return s_none;
}

inline const UnkRumbleChannels& UnkRumbleChannelsAll() {
    static UnkRumbleChannels s_all asm("g_unk_7101d58748")(~UnkRumbleChannelsNone().bits & 0x1f);
    return s_all;
}
