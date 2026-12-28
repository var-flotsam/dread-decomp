#pragma once

// UnkTU2599: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2599,
// 0x7100f18890-0x7100f7de18). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace env_move {
struct CEnvironmentData;
}

// Moves one 0x3a8-byte environment-data value into another.
void fn_7100f44fd8(env_move::CEnvironmentData* self, env_move::CEnvironmentData* other);
void fn_7100f799b0(void*, u32);  // Resizes an array.
void fn_7100f7a7c8(void*, u32);  // Resizes an array.
extern char g_unk_7101cab220[];  // SFogTransition's.
extern char g_unk_7101cab338[];  // SVerticalFogTransition's.
extern char g_unk_7101cab248[];
extern char g_unk_7101cab270[];
extern char g_unk_7101cab298[];
extern char g_unk_7101cab2c0[];
extern char g_unk_7101cab2e8[];
extern char g_unk_7101cab310[];
extern char g_unk_7101cab360[];
extern char g_unk_7101cab388[];
extern char g_unk_7101cab3b0[];
extern char g_unk_7101cab3d8[];
char* fn_7100f44150(void*, u32);
char* fn_7100f442c4(void*, u32);
char* fn_7100f44438(void*, u32);
char* fn_7100f445ac(void*, u32);
char* fn_7100f44720(void*, u32);
char* fn_7100f44894(void*, u32);
char* fn_7100f44a08(void*, u32);
char* fn_7100f44b7c(void*, u32);
char* fn_7100f44cf0(void*, u32);
char* fn_7100f44e64(void*, u32);
void fn_7100f79bb0(void*, u32);
void fn_7100f79db4(void*, u32);
void fn_7100f79fb8(void*, u32);
void fn_7100f7a1bc(void*, u32);
void fn_7100f7a3c0(void*, u32);
void fn_7100f7a5c4(void*, u32);
void fn_7100f7a9d8(void*, u32);
void fn_7100f7abdc(void*, u32);
void fn_7100f7ade4(void*, u32);
void fn_7100f7afec(void*, u32);
