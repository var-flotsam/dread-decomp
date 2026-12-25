#pragma once

// CQuarentineDoorComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1250,
// 0x71007ddf80-0x71007dff10). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkQuarentineDoor_b54;
void ApplyDoorOpenState(UnkQuarentineDoor_b54* self, bool flag);
extern char g_unk_7101a73188[];  // the component's vtable
extern char g_unk_7101a733c8[];  // its state machine's vtable
