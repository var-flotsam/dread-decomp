#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCommanderPlayer_b67a2;
struct UnkShakernautCtrl_b53;

struct UnkCooldownXMsgOwner_ovb0088 {
    u8 pad_0x0[0x220];
    UnkShakernautCtrl_b53* ctrl;  // 0x220
    u8 pad_0x228[0x50];
    UnkCommanderPlayer_b67a2* player;  // 0x278
};
