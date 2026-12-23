#pragma once

// The Chozo warrior's tuning values (g_tunable_char_class_chozo_warrior_ai_component, among the statics of CChozoWarriorAIComponent's unit,
// tools/tu_map.py unit 733): read by the AI's attack choice (src/game/CChozoWarriorAIComponent). Only the fields
// read so far are spelled out. Names and layout are placeholders.
#include "types.h"

struct UnkChozoWarriorTuning {
    u8 pad_0x0[0x24];
    f32 grab_time;  // 0x24: how long the warrior's grab lasts
    u32 field_0x28;
    u8 pad_0x2c[0x4];
    f32 field_0x30;
};

extern UnkChozoWarriorTuning g_tunable_char_class_chozo_warrior_ai_component;
