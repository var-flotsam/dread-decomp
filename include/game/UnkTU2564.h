#pragma once

// UnkTU2564: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2564,
// 0x7100e65204-0x7100e768b0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"
void fn_7100e6c960(char*);  // The record's destructor.
struct UnkIdsString40_b49;
// Shrinks a dictionary of 0xc8-byte records to its count.
// Grows a record array to `capacity`.
void fn_7100e6f940(void* array, u32 capacity);
void fn_7100e6fdf4(base::global::CRntSmallDictionary<base::global::CStrId, UnkIdsString40_b49>* self);
struct UnkIdWords4;
// Grows a keyed array of 0x18-byte records (an id and four words) to `capacity`.
void fn_7100e71984(base::global::CRntSmallDictionary<base::global::CStrId, UnkIdWords4>* self, u32 capacity);
// Shrinks a keyed array of 0x18-byte records to its count.
void fn_7100e71e04(base::global::CRntSmallDictionary<base::global::CStrId, UnkIdWords4>* self);
// Destroys a table's 0x18-byte records and their keys (typed as src/game_aca57c/fn_7100e4ee60.cpp defines it).
template <class Value>
struct UnkIdRecordTable;
struct UnkIdRecord18;
void fn_7100e71cc4(UnkIdRecordTable<UnkIdRecord18>* self);
extern base::global::StrIdBase g_unk_71727c8018;
extern base::global::CStrId g_unk_71727c82d8;
extern base::global::CStrId g_unk_71727c82e0;
extern base::global::CStrId g_unk_71727c82e8;
extern base::global::CStrId g_unk_71727c82f0;
extern base::global::CStrId g_unk_71727c82f8;
extern base::global::CStrId g_unk_71727c8300;
extern base::global::CStrId g_unk_71727c8308;
extern base::global::CStrId g_unk_71727c8310;
extern base::global::StrIdBase g_unk_71727c7fe8;
extern base::global::StrIdBase g_unk_71727c7ff0;
extern base::global::StrIdBase g_unk_71727c7ff8;
extern base::global::StrIdBase g_unk_71727c8000;
extern base::global::StrIdBase g_unk_71727c8008;
extern base::global::StrIdBase g_unk_71727c8010;
extern base::global::StrIdBase g_unk_71727c8020;
extern base::global::StrIdBase g_unk_71727c8028;
extern base::global::CStrId g_unk_71727c8058;
extern base::global::CStrId g_unk_71727c8108;
extern base::global::CStrId g_unk_71727c8110;
extern base::global::CStrId g_unk_71727c8198;  // "DoorPresenceL"
extern base::global::CStrId g_unk_71727c81a0;
extern base::global::CStrId g_unk_71727c81a8;  // "DoorShutter"
extern base::global::CStrId g_unk_71727c83b0;  // "PropFootstepPlatform"
extern base::global::CStrId g_unk_71727c8358;
extern base::global::CStrId g_unk_71727c8360;
extern base::global::CStrId g_unk_71727c8368;
extern base::global::CStrId g_unk_71727c8370;
extern base::global::CStrId g_unk_71727c8378;
extern base::global::CStrId g_unk_71727c8380;
extern base::global::CStrId g_unk_71727c83a8;
extern base::global::CStrId g_unk_71727c83c0;
extern base::global::CStrId g_unk_71727c83c8;
extern base::global::CStrId g_unk_71727c81e8;
extern base::global::CStrId g_unk_71727c8390;
extern base::global::CStrId g_unk_71727c8398;
extern base::global::CStrId g_unk_71727c83a0;
extern base::global::CStrId g_unk_71727c81f0;
extern base::global::CStrId g_unk_71727c81f8;
extern base::global::CStrId g_unk_71727c8200;
extern base::global::CStrId g_unk_71727c8208;
extern base::global::CStrId g_unk_71727c8210;
extern base::global::CStrId g_unk_71727c8218;
extern base::global::CStrId g_unk_71727c8220;
extern base::global::CStrId g_unk_71727c8188;
extern base::global::CStrId g_unk_71727c8190;
extern base::global::CStrId g_unk_71727c8030;
extern base::global::CStrId g_unk_71727c8040;
extern base::global::CStrId g_unk_71727c8078;
extern base::global::CStrId g_unk_71727c8320;
extern base::global::CStrId g_unk_71727c8328;
extern base::global::CStrId g_unk_71727c8330;
extern base::global::CStrId g_unk_71727c8338;
extern base::global::CStrId g_unk_71727c8340;
extern base::global::CStrId g_unk_71727c8348;
extern base::global::CStrId g_unk_71727c8118;
extern base::global::CStrId g_unk_71727c8120;
extern base::global::CStrId g_unk_71727c8128;
extern base::global::CStrId g_unk_71727c8130;
extern base::global::CStrId g_unk_71727c8138;
extern base::global::CStrId g_unk_71727c8140;
extern base::global::CStrId g_unk_71727c8148;
extern base::global::CStrId g_unk_71727c8150;
extern base::global::CStrId g_unk_71727c8158;
extern base::global::CStrId g_unk_71727c8160;
extern base::global::CStrId g_unk_71727c8168;
extern base::global::CStrId g_unk_71727c8170;
extern base::global::CStrId g_unk_71727c8178;
extern base::global::CStrId g_unk_71727c8180;
extern base::global::CStrId g_unk_71727c81b0;
extern base::global::CStrId g_unk_71727c81b8;
extern base::global::CStrId g_unk_71727c81c0;
extern base::global::CStrId g_unk_71727c81c8;
extern base::global::CStrId g_unk_71727c81d0;
extern base::global::CStrId g_unk_71727c81d8;
extern base::global::CStrId g_unk_71727c8238;
extern base::global::CStrId g_unk_71727c8240;
extern base::global::CStrId g_unk_71727c8248;
extern base::global::CStrId g_unk_71727c8250;
extern base::global::CStrId g_unk_71727c8258;
extern base::global::CStrId g_unk_71727c8260;
extern base::global::CStrId g_unk_71727c8268;
extern base::global::CStrId g_unk_71727c8270;
extern base::global::CStrId g_unk_71727c8278;
extern base::global::CStrId g_unk_71727c8280;
extern base::global::CStrId g_unk_71727c8288;
extern base::global::CStrId g_unk_71727c8290;
extern base::global::CStrId g_unk_71727c8298;
extern base::global::CStrId g_unk_71727c82a0;
extern base::global::CStrId g_unk_71727c82a8;
extern base::global::CStrId g_unk_71727c82b0;
extern base::global::CStrId g_unk_71727c82b8;
extern base::global::CStrId g_unk_71727c8318;
extern char g_unk_71727c83d8[];
extern base::global::CStrId g_unk_71727c80a0;
extern base::global::CStrId g_unk_71727c80f8;
extern base::global::CStrId g_unk_71727c8100;
extern base::global::CStrId g_unk_71727c81e0;
u64 fn_7100e68f20(u32 p0);
extern base::global::CStrId g_unk_71727c82c0;
