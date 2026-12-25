#pragma once

// CBTObserverComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2216,
// 0x7100ca6844-0x7100cab490). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/UnkPairArrays.h"
#include "types.h"

struct CBlackboard;
struct UnkGameManagerSub_0x1af8;
struct UnkObserverGroupOwner_ovb0055;
struct UnkObserverGroupItems_ovb0055;
struct UnkOwner_7100ca7634;
struct UnkObserverSlotMap;

// The observer's first callback: hands the slot `*id` names in the map at +0x128 (game/UnkObserverSlotMap.h), if
// any, to fn_7100ca0118; answers false.
bool fn_7100caacd0(UnkObserverSlotMap* manager, const u32* id);

extern void* g_unk_7101aa52d0[];
extern char g_unk_7101aa52b0[];  // The observer's vtable.
extern void* g_unk_7101aa5328[];
void fn_7100ca7a60(UnkGameManagerSub_0x1af8* self, CBlackboard* blackboard, const base::global::CStrId* section);
void fn_7100ca9158(base::UnkPairArrays* pairs, u32 capacity);  // Reserves room for `capacity` pairs.
// Adds (or finds) the observer group under `key` and answers its items.
UnkObserverGroupItems_ovb0055* fn_7100ca7510(UnkObserverGroupOwner_ovb0055* self, const base::global::CStrId* key);
// Answers the value the hash map at +0x8 keeps under `key`, or null.
void* fn_7100ca7634(UnkOwner_7100ca7634* self, const base::global::CStrId* key);
void* fn_7100ca719c(void* manager, u32 id);
