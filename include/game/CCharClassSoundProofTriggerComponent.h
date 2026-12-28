#pragma once

// CCharClassSoundProofTriggerComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1544,
// 0x7100a2f520-0x7100a30cd0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkTargetLink_ovb0130;
struct UnkWeakTarget;
struct UnkLink_ovb0130;

extern void* g_unk_7101a8e0f8[];
void fn_7100a30a9c(UnkTargetLink_ovb0130* self, UnkWeakTarget* target);
bool fn_7100a30948(base::global::CRntVector<UnkLink_ovb0130>* self, UnkLink_ovb0130* link);
extern const u32 g_unk_717274723c __attribute__((visibility("hidden")));
