#pragma once

// CCharClassKraidAttack: functions of this translation unit that other files call (tools/tu_map.py unit 903,
// 0x71005dbb78-0x71005dc060). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
void fn_71005dbdd4(void* self);
void fn_71005dbe04(void* self);  // Derived classes call it as their base's destructor.
namespace base { namespace reflection { struct UnkTunable; } }
// Kraid's tunables object; its users read it through their own views of the fields.
extern base::reflection::UnkTunable g_tunable_char_class_kraid_ai_component;
