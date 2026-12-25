#pragma once

// UnkTU1454: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1454,
// 0x7100982c7c-0x710098834c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
extern void* g_unk_7101a86030[];
extern void* g_unk_7101a86238[];
extern void* g_unk_7101a86278[];
extern void* g_unk_7101a86130[];
extern void* g_unk_7101a861e0[];

struct UnkGrappleSwing_TU1454;
struct UnkGrappleInput_TU1454;
struct UnkGrappleRope_TU1454;
struct Unk_l985774;

void fn_7100984e54(UnkGrappleSwing_TU1454* self, const UnkGrappleRope_TU1454* rope, f32 value, s32 kind);
bool fn_7100985390(UnkGrappleSwing_TU1454* self, const UnkGrappleInput_TU1454* input,
                   const UnkGrappleRope_TU1454* rope, const f32* dt);
void fn_710098558c(UnkGrappleSwing_TU1454* self, const UnkGrappleRope_TU1454* rope, const f32* dt);
bool fn_7100985774(Unk_l985774* self);
