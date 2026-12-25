#pragma once

// The Chozo warrior's tuning values (g_tunable_char_class_chozo_warrior_ai_component, among the statics of CChozoWarriorAIComponent's unit,
// tools/tu_map.py unit 733): read by the AI's attack choice (src/game/CChozoWarriorAIComponent). Only the fields
// read so far are spelled out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkChozoWarriorTuning {
    u8 pad_0x0[0x24];
    f32 grab_time;  // 0x24: how long the warrior's grab lasts
    u32 field_0x28;
    f32 block_angle;  // 0x2c: how far to the side the warrior still blocks a hit
    f32 field_0x30;
    bool guard_enabled;  // 0x34: whether a blocked hit is answered with the guard animation
    f32 guard_time;      // 0x38: the wait before the next one
};

extern UnkChozoWarriorTuning g_tunable_char_class_chozo_warrior_ai_component;
