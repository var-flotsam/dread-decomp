#pragma once

// UnkTU180: functions and globals of this translation unit that other files use (tools/tu_map.py unit 180,
// 0x710015c520-0x710015e4ac). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGfxProgram;

struct UnkUniformTables;  // a program state's uniform tables, one per stage
void fn_710015e1f0(UnkUniformTables* state, u32 stage, u64 location, u32 count, const f32* values);
void fn_710015e020(UnkUniformTables* state, u32 stage, u64 location, bool value);
void fn_710015e110(UnkUniformTables* state, u32 stage, u64 location, u32 count, const s32* values);
extern u32 g_unk_716e2a1438;  // Live records of the first table.
extern u32 g_unk_716e2a3440;  // Live programs.
extern UnkGfxProgram* g_unk_716e2a3448;  // The bound program.
extern u8 g_unk_716e2a3450;  // Set when any uniform block changed.
// Copies `count` vectors from `data` into the uniform block bound at `location` of one stage's table.
void fn_710015e2d0(UnkUniformTables* state, u32 stage, u64 location, u32 a, u32 count, const void* data);
struct UnkUniformTable;
struct UnkNamedValueTable;
// The name lookups (src/game/UnkTU180/UnkTU180_NameLookup.cpp): a uniform range's handle by name in
// one stage's table, a uniform block's index by name, and a named value.
bool FindUniformLocationByName(UnkUniformTables* self, u32 kind, u64* out, const char* name);
bool FindBlockHandleByName(UnkUniformTable* table, const void* name, u32* outIndex);
bool fn_710015e600(UnkNamedValueTable* table, const void* name, u32* outValue);
