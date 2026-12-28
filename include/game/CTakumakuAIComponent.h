#pragma once

// CTakumakuAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1079,
// 0x71006d3ba4-0x71006d6868). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkTakumakuAI_ovb0135;

bool fn_71006d44a0(void*);
extern f32 g_unk_7101a67de8;

// The component as its layer weight's setter reads it (CTakumakuAIComponent_Layer_ovb0012.cpp).
struct UnkTakumakuLayer_b0012;
// Forwards the layer weight to the owner's anim-tree layer node.
void fn_71006d6038(UnkTakumakuLayer_b0012* self, f32 value);
const base::global::CStrId* fn_71006d40cc(UnkTakumakuAI_ovb0135* ai);

// Builds a request: weak references to two objects and a copy of the settings.
struct UnkTakumakuRequest;
struct UnkTakumakuSettings;
struct UnkWeakTarget;
void fn_71006d4d4c(UnkTakumakuRequest* self, UnkWeakTarget* owner, const UnkTakumakuSettings* src,
                   UnkWeakTarget* other);
