#pragma once

// CCharClassSteamJetComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1350,
// 0x7100898fbc-0x71008a0268). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkSteamJet_ovb0008;
struct UnkWaterTarget;
UnkWaterTarget* fn_710089a1b0(void* object);
base::reflection::ReflectedObject* fn_7100899610(void* owner);  // The owner's "ACTIVATABLE" component.
extern void* g_unk_7101a7cad8[];
void fn_710089ebd0(UnkSteamJet_ovb0008* self);
void fn_710089ed88(UnkSteamJet_ovb0008* self, bool on);
