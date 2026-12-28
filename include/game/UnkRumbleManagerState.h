#pragma once

// The rumble manager's state (CTunableRumbleManager): its table of players, the strength scale and the effects.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRumbleEffectState_l073af8;
struct UnkRumblePlayer;
struct UnkRumblePlayer_l06f914;

struct UnkRumbleManagerState_l073af8 {
    u8 pad_0x0[0x20a0];
    UnkRumblePlayer** players;       // 0x20a0
    UnkRumblePlayer_l06f914** keys;  // 0x20a8
    u32 count;                       // 0x20b0
    u8 pad_0x20b4[0x14];
    f32 scale;  // 0x20c8
    u8 pad_0x20cc[0x8c];
    base::global::CRntVector<UnkRumbleEffectState_l073af8*> effects;  // 0x2158
    u8 pad_0x2180[0x68];
    u8 field_0x21e8[0x20];
    bool scale_pending;  // 0x2208

    UnkRumblePlayer** begin() { return players; }
    UnkRumblePlayer** end() { return players + count; }

    // The key the player is held under.
    UnkRumblePlayer_l06f914* KeyOf(UnkRumblePlayer* player) const {
        u64 i = 0;
        while (i < count && players[i] != player)
            ++i;
        return keys[i];
    }
};
static_assert(__builtin_offsetof(UnkRumbleManagerState_l073af8, scale) == 0x20c8, "scale");
static_assert(__builtin_offsetof(UnkRumbleManagerState_l073af8, effects) == 0x2158, "effects");
static_assert(__builtin_offsetof(UnkRumbleManagerState_l073af8, field_0x21e8) == 0x21e8, "field_0x21e8");
static_assert(__builtin_offsetof(UnkRumbleManagerState_l073af8, scale_pending) == 0x2208, "scale_pending");
