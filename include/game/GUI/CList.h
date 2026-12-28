#pragma once

// CList: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2759,
// 0x71011fe900-0x7101201cfc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

struct UnkStruct_71011ff97c;
struct UnkList_ovb0059;

extern base::global::CStrId g_unk_7172a10df0 __attribute__((visibility("hidden")));
void fn_71012004ac(UnkList_ovb0059* self);
char* fn_7101201658(char* p0);
void CList_SelectItemById(UnkList_ovb0059* self, const base::global::CStrId* id);
void fn_71011ff97c(UnkStruct_71011ff97c* self, bool quiet);
void fn_710120186c(UnkGuiDisplayObject* list);
char* fn_7101201558(char* p0, u32 p1);
