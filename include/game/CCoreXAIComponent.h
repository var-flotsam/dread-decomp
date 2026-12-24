#pragma once

// CCoreXAIComponent: functions of this translation unit that other files call (tools/tu_map.py unit 759,
// 0x71004d94c8-0x71004db918). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkActor;
struct UnkXParasiteAI;
UnkXParasiteAI* fn_71004daf78(UnkActor* actor);  // The actor's X parasite AI component, or null.
char* fn_71004dad10(UnkActor*);
void fn_71004db440(void* component, UnkActor* owner);
