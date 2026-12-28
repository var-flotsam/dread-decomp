#pragma once

// CDaivoSpitAttack: functions of this translation unit that other files call (tools/tu_map.py unit 761,
// 0x71004dbdc0-0x71004dd0e0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkDaivoController_b46a1;
UnkDaivoController_b46a1* fn_71004dc4b4(void* owner);

// The mouth's point on the Daivo's model (also read by CDaivoAIComponent's probe).
extern const u64 g_unk_7101649be0;
