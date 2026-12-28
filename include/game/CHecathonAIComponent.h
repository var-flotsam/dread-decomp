#pragma once

// CHecathonAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 865,
// 0x71005a7e70-0x71005ac180). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
extern void* g_unk_7101a4f7f0[];  // The component's vtable.

// The component as include/game/UnkHecathonAI_b60.h lays it out.
struct UnkHecathonAI_b60;
// Turn the attack's timeline entry off / on (the second argument is unused).
void fn_71005ab080(UnkHecathonAI_b60* self, bool);
void fn_71005ab414(UnkHecathonAI_b60* self, bool);
// Reset the attack; end it and re-arm it.
void fn_71005a9eac(UnkHecathonAI_b60* self);
void fn_71005ab918(UnkHecathonAI_b60* self);
// Whether the actor may keep its current turn.
bool fn_71005ab190(UnkHecathonAI_b60* self);
// Moves the plankton strip above the actor; `keep` leaves it as it stands.
void fn_71005aae70(UnkHecathonAI_b60* self, f32 dt, bool keep);

struct UnkHecathonKey_b60;
extern UnkHecathonKey_b60 g_unk_710164a0b8;  // reached through the GOT
