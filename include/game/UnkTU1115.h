#pragma once

// UnkTU1115: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1115,
// 0x71006f8120-0x71006fbadc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "types.h"

struct UnkQueryEntry_b50;
struct UnkObject_l6f86c4;
struct UnkStrIdPairList_l6f86c4;
void fn_71006f86c4(UnkObject_l6f86c4* self, const UnkStrIdPairList_l6f86c4* known);

// Appends an object under its id and returns the object slot.
u64* AppendU32KeyU64ValueToSmallDictionary(void* map, const u32* key, UnkQueryEntry_b50* const* entry);
extern void* g_unk_7101a6b7f8[];  // The object vtable.
extern void* g_unk_7101a6b820[];  // The registry vtable.
extern u32 g_unk_7101a6b7f0;

// Reserves room in a registry's dictionary of records.
struct UnkEntry_l6fb648;
using UnkEntryPairArray_l6fb648 = base::global::CRntSmallDictionary<u32, UnkEntry_l6fb648>;
void fn_71006fb648(UnkEntryPairArray_l6fb648* self, u32 capacity);

// Sets the value of a registry's record under a key, adding the record when there is none. The registry is
// the 0xd0-byte object of game/UnkLuaDoorTarget.h.
struct UnkLuaDoorObj;
void fn_71006fa570(UnkLuaDoorObj* registry, u32 key, u32 value);
