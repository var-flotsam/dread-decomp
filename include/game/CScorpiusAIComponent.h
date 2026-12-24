#pragma once

// CScorpiusAIComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1027,
// 0x7100690c70-0x7100698984). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkScorpiusAI_b59a4;
struct CScorpiusAIComponent;
struct UnkScorpiusKey_b59a4;
bool fn_710069409c(UnkScorpiusAI_b59a4* self, const UnkScorpiusKey_b59a4* id, bool flag, f32 a, f32 b);
// Enters a stage: `start` sets the started flag and tells the target's state machine; `alternate` picks
// which pair of timeline masks is set the first time (layout: game/CScorpiusAIComponentLayout.h).
void fn_71006935a4(CScorpiusAIComponent* self, bool start, bool alternate);
void* fn_7100692bb0(void* owner);
// Leaves the stage: `stop` clears the started flag and tells the target's state machine; `alternate` as above.
void fn_7100692c8c(CScorpiusAIComponent* self, bool stop, bool alternate);
char* fn_710069408c(char* p0);
