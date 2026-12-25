#pragma once

// CScenario: functions of this translation unit that other files call (tools/tu_map.py unit 2735,
// 0x710119ea2c-0x71011a4eb4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkScenarioKey_ovb0032;
struct UnkScenarioLayer_ovb0032;
struct UnkGameManagerSub_0x608;

void fn_71011a2a24(UnkGameManagerSub_0x608* scenario, void* object);  // Takes an object off the scenario's lists.
void fn_71011a1d00(UnkGameManagerSub_0x608* self);  // Removes the scenario's collision handles from the manager and empties the array.
void fn_71011a2770(UnkGameManagerSub_0x608* points, void* object);
// Reads the string id under the property `name` names (refl_GetKeyedValue for CStrId).
void fn_71011a2fd0(UnkGameManagerSub_0x608* self, const base::global::CStrId& id, bool arg2);
base::global::CStrId fn_71011a2fbc(UnkGameManagerSub_0x608*);
char* fn_71011a2d7c(UnkGameManagerSub_0x608* scenario);
// Registers the actors of the group `id` of layer `index` (the scenario itself is an array of 0xc8-byte layers)
// with the game manager. Always returns 1.
u64 fn_71011a32d8(UnkGameManagerSub_0x608* self, u32 index, const base::global::CStrId& id, bool flag);
void* fn_71011a3234(UnkScenarioLayer_ovb0032* layers, u32 index, UnkScenarioKey_ovb0032* const* key);
