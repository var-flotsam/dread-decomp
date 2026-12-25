#pragma once

// CTunableRumbleManager: functions and globals of this translation unit that other files use (tools/tu_map.py unit 51,
// 0x7100072564-0x7100075db8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFileHashMap.h"
#include "base/global/CFilePathStrId.h"
#include "base/input/UnkRumbleManager.h"
#include "types.h"

struct UnkTunableRumbleManager_b0068;
struct UnkHandleTarget;

// The file path id of the rumble file `name` (false when there is no name). It keeps no pointer to `out`.
bool fn_7100072c00(const void* name, base::global::CFilePathStrId* out __attribute__((noescape)));

void fn_7100075104(void* self);  // A destructor (its callers register it).
extern void* g_unk_7101a1a5a8[];
void fn_7100074e3c(base::input::UnkRumbleManager* self, bool enabled);
void fn_7100074f94(base::input::UnkRumbleManager* self, const u32* mask);
void fn_7100073f48(base::input::UnkRumbleManager* self, bool stopAll, bool unloadAll);
bool fn_710007453c(base::input::UnkRumbleManager* self);
UnkHandleTarget* fn_7100075b9c(void* slots, u32 index);
void fn_7100075020(UnkTunableRumbleManager_b0068* self, bool flag, const u32* channels);
// Erases the file cache's node for `key` and returns the next node in list order.
void* fn_71000741d4(UnkFileHashMap* m, const base::UnkStrIdMemberOf<g_file_path_pool>* key);
