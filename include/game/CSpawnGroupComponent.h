#pragma once

// CSpawnGroupComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2703,
// 0x71011173fc-0x7101120afc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkSpawnGroupKey;
struct UnkSpawnGroupList_ovb0065;
struct UnkSubAreaEntityList;
struct UnkWeakTarget;
UnkSubAreaEntityList* fn_7101119514();
void fn_7101119a50(void* p);
extern UnkSpawnGroupKey g_unk_7172a067c0 __attribute__((visibility("hidden")));
void fn_710111b96c(UnkSpawnGroupList_ovb0065* self, UnkWeakTarget* target);  // takes a spawned entity in
void fn_710111fd80(void*, void*);
extern UnkProperty g_unk_7172a065e0;
extern UnkProperty g_unk_7172a06608;
extern UnkSpawnGroupKey g_unk_7172a067b8 __attribute__((visibility("hidden")));
extern void* g_unk_7101cb2680[];
