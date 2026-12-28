#pragma once

// CCooldownXBossWindTunnelAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 751,
// 0x71004cb200-0x71004cce00). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkCooldownActorState_l4d43dc;
struct UnkCooldownActor_l4d43dc;
struct UnkWindTunnelEnd_ovb0265;

extern void* g_unk_7101a3eae0[];
extern base::global::CStrId g_unk_71726d8110 __attribute__((visibility("hidden")));
void fn_71004cbc28(UnkWindTunnelEnd_ovb0265* self);
extern const base::global::CStrId g_unk_71726d8108 __attribute__((visibility("hidden")));

struct UnkWindTunnelEnd_ovb0265;
void fn_71004cbaa8(UnkWindTunnelEnd_ovb0265* self);
UnkCooldownActorState_l4d43dc* fn_71004cc860(UnkCooldownActor_l4d43dc* actor);
