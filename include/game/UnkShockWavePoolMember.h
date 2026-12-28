#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSpitclawkAIComponent.h"

struct UnkShockWavePoolMember {
    u8 unk_0x0[0x228];
    ~UnkShockWavePoolMember() { fn_71006c9404(this); }
};

// The member's assignment: copies `other` into `self` and returns `self`.
UnkShockWavePoolMember* fn_71009f5d50(UnkShockWavePoolMember* self, const UnkShockWavePoolMember* other);
